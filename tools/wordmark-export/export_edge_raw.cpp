#include "raw_export_common.hpp"

#include <blaine/demo/wordmark_scene.hpp>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace
{

constexpr int width = 1920;
constexpr int height = 1080;
constexpr int circle_texture_size = 32;
constexpr std::size_t preferred_frame_count = 450;
constexpr std::size_t preferred_fps = 60;
constexpr std::size_t preferred_hold_last_frame = 419;
constexpr std::size_t preferred_fade_last_frame = 449;

void apply_preferred_fade(SDL_Renderer* renderer, std::size_t frame)
{
    if (frame <= preferred_hold_last_frame)
    {
        return;
    }

    const double fade_progress =
        static_cast<double>(frame - preferred_hold_last_frame) /
        static_cast<double>(preferred_fade_last_frame - preferred_hold_last_frame);
    const auto black_alpha = static_cast<std::uint8_t>(
        std::lround(fade_progress * 255.0));
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, black_alpha);
    if (SDL_RenderFillRect(renderer, nullptr) != 0)
    {
        throw std::runtime_error{std::string{"preferred fade rendering failed: "} +
                                 SDL_GetError()};
    }
}

class CircleBatch
{
public:
    explicit CircleBatch(SDL_Renderer* renderer)
        : renderer_{renderer}
    {
        SDL_Surface* surface = SDL_CreateRGBSurfaceWithFormat(
            0, circle_texture_size, circle_texture_size, 32, SDL_PIXELFORMAT_RGBA32);
        if (surface == nullptr)
        {
            throw std::runtime_error{std::string{"circle surface creation failed: "} +
                                     SDL_GetError()};
        }
        auto* pixels = static_cast<std::uint32_t*>(surface->pixels);
        const int pitch_pixels = surface->pitch / static_cast<int>(sizeof(std::uint32_t));
        constexpr float center = (static_cast<float>(circle_texture_size) - 1.0F) * 0.5F;
        constexpr float radius = center - 0.5F;
        for (int y = 0; y < circle_texture_size; ++y)
        {
            for (int x = 0; x < circle_texture_size; ++x)
            {
                const float dx = static_cast<float>(x) - center;
                const float dy = static_cast<float>(y) - center;
                const float distance = std::sqrt(dx * dx + dy * dy);
                const float coverage = std::clamp(radius + 0.75F - distance, 0.0F, 1.0F);
                const auto alpha = static_cast<std::uint8_t>(std::lround(coverage * 255.0F));
                pixels[y * pitch_pixels + x] =
                    SDL_MapRGBA(surface->format, 255, 255, 255, alpha);
            }
        }
        texture_ = SDL_CreateTextureFromSurface(renderer_, surface);
        SDL_FreeSurface(surface);
        if (texture_ == nullptr)
        {
            throw std::runtime_error{std::string{"circle texture creation failed: "} +
                                     SDL_GetError()};
        }
        SDL_SetTextureBlendMode(texture_, SDL_BLENDMODE_BLEND);
    }

    ~CircleBatch()
    {
        SDL_DestroyTexture(texture_);
    }

    void draw(const std::vector<blaine::demo::DrawParticle>& particles, bool glow_pass)
    {
        vertices_.clear();
        indices_.clear();
        vertices_.reserve(particles.size() * 4U);
        indices_.reserve(particles.size() * 6U);
        for (const auto& particle : particles)
        {
            if (particle.color.alpha == 0 || (glow_pass && !particle.glow))
            {
                continue;
            }
            const float radius = glow_pass ? particle.radius * 2.9F : particle.radius;
            const SDL_Color color{
                particle.color.red,
                particle.color.green,
                particle.color.blue,
                glow_pass
                    ? static_cast<std::uint8_t>(std::min<int>(24, particle.color.alpha / 9))
                    : particle.color.alpha,
            };
            const int base = static_cast<int>(vertices_.size());
            vertices_.push_back({{particle.x - radius, particle.y - radius}, color, {0.0F, 0.0F}});
            vertices_.push_back({{particle.x + radius, particle.y - radius}, color, {1.0F, 0.0F}});
            vertices_.push_back({{particle.x + radius, particle.y + radius}, color, {1.0F, 1.0F}});
            vertices_.push_back({{particle.x - radius, particle.y + radius}, color, {0.0F, 1.0F}});
            indices_.insert(indices_.end(), {base, base + 1, base + 2, base, base + 2, base + 3});
        }
        if (!vertices_.empty() &&
            SDL_RenderGeometry(renderer_,
                               texture_,
                               vertices_.data(),
                               static_cast<int>(vertices_.size()),
                               indices_.data(),
                               static_cast<int>(indices_.size())) != 0)
        {
            throw std::runtime_error{std::string{"particle batch failed: "} + SDL_GetError()};
        }
    }

private:
    SDL_Renderer* renderer_{};
    SDL_Texture* texture_{};
    std::vector<SDL_Vertex> vertices_;
    std::vector<int> indices_;
};

class CleanComposite
{
public:
    CleanComposite(SDL_Renderer* renderer, const blaine::demo::SourceImage& image)
        : renderer_{renderer}, source_width_{image.width()}, source_height_{image.height()}
    {
        static_assert(sizeof(blaine::demo::RgbaPixel) == 4);
        texture_ = SDL_CreateTexture(renderer_,
                                     SDL_PIXELFORMAT_RGBA32,
                                     SDL_TEXTUREACCESS_STATIC,
                                     static_cast<int>(source_width_),
                                     static_cast<int>(source_height_));
        if (texture_ == nullptr)
        {
            throw std::runtime_error{std::string{"clean composite texture creation failed: "} +
                                     SDL_GetError()};
        }
        if (SDL_UpdateTexture(texture_,
                             nullptr,
                             image.pixels().data(),
                             static_cast<int>(source_width_ * sizeof(blaine::demo::RgbaPixel))) != 0 ||
            SDL_SetTextureBlendMode(texture_, SDL_BLENDMODE_BLEND) != 0 ||
            SDL_SetTextureScaleMode(texture_, SDL_ScaleModeLinear) != 0)
        {
            throw std::runtime_error{std::string{"clean composite texture setup failed: "} +
                                     SDL_GetError()};
        }
    }

    ~CleanComposite()
    {
        SDL_DestroyTexture(texture_);
    }

    void draw(const blaine::demo::WordmarkScene& scene)
    {
        const double opacity = scene.clean_composite_opacity();
        if (opacity <= 0.0)
        {
            return;
        }
        if (SDL_SetTextureAlphaMod(
                texture_, static_cast<std::uint8_t>(std::lround(opacity * 255.0))) != 0)
        {
            throw std::runtime_error{std::string{"clean composite alpha failed: "} +
                                     SDL_GetError()};
        }
        const auto placement = blaine::demo::aspect_fit(
            source_width_, source_height_, static_cast<float>(width), static_cast<float>(height));
        const SDL_FRect destination{
            placement.left, placement.top, placement.width, placement.height};
        if (SDL_RenderCopyF(renderer_, texture_, nullptr, &destination) != 0)
        {
            throw std::runtime_error{std::string{"clean composite rendering failed: "} +
                                     SDL_GetError()};
        }
    }

private:
    SDL_Renderer* renderer_{};
    SDL_Texture* texture_{};
    std::size_t source_width_{};
    std::size_t source_height_{};
};

}

int main(int argc, char** argv)
{
    try
    {
        if (argc != 6 && argc != 7)
        {
            throw std::invalid_argument{
                "usage: export_edge_raw PNG RAW FRAME_COUNT FPS MODE [preferred]"};
        }
        const std::size_t frame_count =
            blaine::exporter::parse_positive_size(argv[3], "frame count");
        const std::size_t fps = blaine::exporter::parse_positive_size(argv[4], "fps");
        const std::string_view mode_text{argv[5]};
        const auto mode = mode_text == "literal" ? blaine::demo::DensityMode::literal
                                                  : blaine::demo::DensityMode::adaptive;
        if (mode_text != "literal" && mode_text != "adaptive")
        {
            throw std::invalid_argument{"mode must be literal or adaptive"};
        }
        const bool preferred_timeline = argc == 7 && std::string_view{argv[6]} == "preferred";
        if (argc == 7 && !preferred_timeline)
        {
            throw std::invalid_argument{"optional timeline must be preferred"};
        }
        if (preferred_timeline &&
            (frame_count != preferred_frame_count || fps != preferred_fps))
        {
            throw std::invalid_argument{
                "preferred timeline requires exactly 450 frames at 60 fps"};
        }

        const auto image = blaine::demo::SourceImage::load_png(argv[1]);
        const auto targets = blaine::demo::WordmarkTargets::derive(image, mode);
        blaine::demo::WordmarkScene scene{targets};
        blaine::exporter::SdlSession session;
        blaine::exporter::SoftwareCanvas canvas{width, height};
        CircleBatch batch{canvas.renderer()};
        CleanComposite composite{canvas.renderer(), image};
        std::ofstream output = blaine::exporter::open_raw_output(argv[2]);
        for (std::size_t frame = 0; frame < frame_count; ++frame)
        {
            const double time = static_cast<double>(frame) / static_cast<double>(fps);
            scene.update(time - scene.elapsed_seconds());
            const auto background = targets.background();
            SDL_SetRenderDrawColor(canvas.renderer(),
                                   background.red,
                                   background.green,
                                   background.blue,
                                   background.alpha);
            SDL_RenderClear(canvas.renderer());
            const auto particles = scene.draw_data(static_cast<float>(width),
                                                   static_cast<float>(height));
            batch.draw(particles, true);
            batch.draw(particles, false);
            composite.draw(scene);
            if (preferred_timeline)
            {
                apply_preferred_fade(canvas.renderer(), frame);
            }
            canvas.write_frame(output);
        }
        std::cerr << "exported edge frames=" << frame_count
                  << " particles=" << scene.particle_count() << '\n';
        return EXIT_SUCCESS;
    }
    catch (const std::exception& error)
    {
        std::cerr << "edge raw export failure: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
