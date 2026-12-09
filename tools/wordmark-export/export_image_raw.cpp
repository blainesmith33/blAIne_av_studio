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
            if (glow_pass && !particle.glow)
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

}

int main(int argc, char** argv)
{
    try
    {
        if (argc != 7)
        {
            throw std::invalid_argument{
                "usage: export_image_raw PNG RAW FRAME_COUNT FPS MODE BACKGROUND"};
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

        const auto image = blaine::demo::SourceImage::load_png(argv[1]);
        const auto targets = blaine::demo::WordmarkTargets::derive(image, mode);
        blaine::demo::WordmarkScene scene{targets};
        const bool source_background = std::string_view{argv[6]} == "source";
        if (!source_background && std::string_view{argv[6]} != "fixed")
        {
            throw std::invalid_argument{"background must be source or fixed"};
        }
        const blaine::demo::RgbaPixel background = source_background
                                                       ? targets.background()
                                                       : blaine::demo::RgbaPixel{16, 20, 25, 255};

        blaine::exporter::SdlSession session;
        blaine::exporter::SoftwareCanvas canvas{width, height};
        CircleBatch batch{canvas.renderer()};
        std::ofstream output = blaine::exporter::open_raw_output(argv[2]);
        for (std::size_t frame = 0; frame < frame_count; ++frame)
        {
            const double time = static_cast<double>(frame) / static_cast<double>(fps);
            scene.update(time - scene.elapsed_seconds());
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
            canvas.write_frame(output);
        }
        std::cerr << "exported image frames=" << frame_count
                  << " particles=" << scene.particle_count() << '\n';
        return EXIT_SUCCESS;
    }
    catch (const std::exception& error)
    {
        std::cerr << "image raw export failure: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
