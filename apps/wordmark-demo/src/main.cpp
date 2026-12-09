#include <blaine/demo/wordmark_scene.hpp>

#include <SDL.h>

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

namespace
{

constexpr int default_window_width = 1280;
constexpr int default_window_height = 800;
constexpr int circle_texture_size = 32;

struct Dimensions
{
    int width{};
    int height{};
};

const char* mode_name(blaine::demo::DensityMode mode) noexcept
{
    return mode == blaine::demo::DensityMode::literal ? "literal" : "adaptive";
}

Dimensions parse_dimensions(std::string_view text)
{
    const std::size_t separator = text.find('x');
    if (separator == std::string_view::npos)
    {
        throw std::invalid_argument{"dimensions must use WIDTHxHEIGHT"};
    }

    Dimensions result;
    const auto width_result = std::from_chars(text.data(), text.data() + separator, result.width);
    const auto height_result = std::from_chars(
        text.data() + separator + 1, text.data() + text.size(), result.height);
    if (width_result.ec != std::errc{} || width_result.ptr != text.data() + separator ||
        height_result.ec != std::errc{} || height_result.ptr != text.data() + text.size() ||
        result.width <= 0 || result.height <= 0 ||
        result.width > 7680 || result.height > 4320)
    {
        throw std::invalid_argument{"capture dimensions must be positive and at most 7680x4320"};
    }
    return result;
}

double parse_capture_time(std::string_view text)
{
    double result = 0.0;
    const auto parsed = std::from_chars(
        text.data(), text.data() + text.size(), result, std::chars_format::general);
    if (parsed.ec != std::errc{} || parsed.ptr != text.data() + text.size() ||
        !std::isfinite(result) || result < 0.0 || result > 3'600.0)
    {
        throw std::invalid_argument{"capture time must be between 0 and 3600 seconds"};
    }
    return result;
}

class SdlSession
{
public:
    SdlSession()
    {
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0)
        {
            throw std::runtime_error{std::string{"SDL initialization failed: "} + SDL_GetError()};
        }
    }

    ~SdlSession()
    {
        SDL_Quit();
    }

    SdlSession(const SdlSession&) = delete;
    SdlSession& operator=(const SdlSession&) = delete;
};

class WindowAndRenderer
{
public:
    WindowAndRenderer()
    {
        window_ = SDL_CreateWindow("blAIne Website Brand Particle Proof",
                                   SDL_WINDOWPOS_CENTERED,
                                   SDL_WINDOWPOS_CENTERED,
                                   default_window_width,
                                   default_window_height,
                                   SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE |
                                       SDL_WINDOW_ALLOW_HIGHDPI |
                                       SDL_WINDOW_FULLSCREEN_DESKTOP);
        if (window_ == nullptr)
        {
            throw std::runtime_error{std::string{"window creation failed: "} + SDL_GetError()};
        }

        renderer_ = SDL_CreateRenderer(
            window_, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC |
                             SDL_RENDERER_TARGETTEXTURE);
        if (renderer_ == nullptr)
        {
            renderer_ = SDL_CreateRenderer(
                window_, -1, SDL_RENDERER_SOFTWARE | SDL_RENDERER_TARGETTEXTURE);
        }
        if (renderer_ == nullptr)
        {
            throw std::runtime_error{std::string{"renderer creation failed: "} + SDL_GetError()};
        }

        SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND);
    }

    ~WindowAndRenderer()
    {
        if (renderer_ != nullptr)
        {
            SDL_DestroyRenderer(renderer_);
        }
        if (window_ != nullptr)
        {
            SDL_DestroyWindow(window_);
        }
    }

    WindowAndRenderer(const WindowAndRenderer&) = delete;
    WindowAndRenderer& operator=(const WindowAndRenderer&) = delete;

    [[nodiscard]] SDL_Renderer* renderer() const noexcept
    {
        return renderer_;
    }

    void toggle_fullscreen()
    {
        fullscreen_ = !fullscreen_;
        if (SDL_SetWindowFullscreen(
                window_, fullscreen_ ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0) != 0)
        {
            fullscreen_ = !fullscreen_;
            throw std::runtime_error{std::string{"fullscreen toggle failed: "} + SDL_GetError()};
        }
    }

private:
    SDL_Window* window_{};
    SDL_Renderer* renderer_{};
    bool fullscreen_{true};
};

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
        if (texture_ != nullptr)
        {
            SDL_DestroyTexture(texture_);
        }
    }

    CircleBatch(const CircleBatch&) = delete;
    CircleBatch& operator=(const CircleBatch&) = delete;

    void draw(const std::vector<blaine::demo::DrawParticle>& particles, bool glow_pass)
    {
        vertices_.clear();
        indices_.clear();
        vertices_.reserve(particles.size() * 4U);
        indices_.reserve(particles.size() * 6U);

        for (const blaine::demo::DrawParticle& particle : particles)
        {
            if (particle.color.alpha == 0 || (glow_pass && !particle.glow))
            {
                continue;
            }

            const float radius = glow_pass ? particle.radius * 2.9F : particle.radius;
            SDL_Color color{
                particle.color.red,
                particle.color.green,
                particle.color.blue,
                glow_pass
                    ? static_cast<std::uint8_t>(std::min<int>(24, particle.color.alpha / 9))
                    : particle.color.alpha,
            };
            const int base = static_cast<int>(vertices_.size());
            vertices_.push_back(SDL_Vertex{{particle.x - radius, particle.y - radius}, color, {0.0F, 0.0F}});
            vertices_.push_back(SDL_Vertex{{particle.x + radius, particle.y - radius}, color, {1.0F, 0.0F}});
            vertices_.push_back(SDL_Vertex{{particle.x + radius, particle.y + radius}, color, {1.0F, 1.0F}});
            vertices_.push_back(SDL_Vertex{{particle.x - radius, particle.y + radius}, color, {0.0F, 1.0F}});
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
            throw std::runtime_error{std::string{"batched particle rendering failed: "} +
                                     SDL_GetError()};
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
        : renderer_{renderer},
          source_width_{image.width()},
          source_height_{image.height()}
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
            const std::string error = SDL_GetError();
            SDL_DestroyTexture(texture_);
            texture_ = nullptr;
            throw std::runtime_error{"clean composite texture setup failed: " + error};
        }
    }

    ~CleanComposite()
    {
        if (texture_ != nullptr)
        {
            SDL_DestroyTexture(texture_);
        }
    }

    CleanComposite(const CleanComposite&) = delete;
    CleanComposite& operator=(const CleanComposite&) = delete;

    void draw(const blaine::demo::WordmarkScene& scene, int width, int height)
    {
        const double opacity = scene.clean_composite_opacity();
        if (opacity <= 0.0)
        {
            return;
        }

        const auto alpha = static_cast<std::uint8_t>(std::lround(opacity * 255.0));
        if (SDL_SetTextureAlphaMod(texture_, alpha) != 0)
        {
            throw std::runtime_error{std::string{"clean composite alpha failed: "} +
                                     SDL_GetError()};
        }
        const blaine::demo::Placement placement = blaine::demo::aspect_fit(
            source_width_, source_height_, static_cast<float>(width), static_cast<float>(height));
        const SDL_FRect destination{
            placement.left,
            placement.top,
            placement.width,
            placement.height,
        };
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

void render_scene(SDL_Renderer* renderer,
                  CircleBatch& batch,
                  CleanComposite& composite,
                  const blaine::demo::WordmarkScene& scene,
                  const blaine::demo::RgbaPixel& background,
                  int width,
                  int height)
{
    SDL_SetRenderDrawColor(
        renderer, background.red, background.green, background.blue, background.alpha);
    SDL_RenderClear(renderer);
    const std::vector<blaine::demo::DrawParticle> particles =
        scene.draw_data(static_cast<float>(width), static_cast<float>(height));
    batch.draw(particles, true);
    batch.draw(particles, false);
    composite.draw(scene, width, height);
}

void save_capture(SDL_Renderer* renderer,
                  CircleBatch& batch,
                  CleanComposite& composite,
                  const blaine::demo::WordmarkScene& scene,
                  const blaine::demo::RgbaPixel& background,
                  const std::filesystem::path& path,
                  Dimensions dimensions)
{
    SDL_Texture* target = SDL_CreateTexture(renderer,
                                            SDL_PIXELFORMAT_ARGB8888,
                                            SDL_TEXTUREACCESS_TARGET,
                                            dimensions.width,
                                            dimensions.height);
    if (target == nullptr)
    {
        throw std::runtime_error{std::string{"capture target creation failed: "} + SDL_GetError()};
    }

    if (SDL_SetRenderTarget(renderer, target) != 0)
    {
        const std::string error = SDL_GetError();
        SDL_DestroyTexture(target);
        throw std::runtime_error{"capture target selection failed: " + error};
    }

    render_scene(renderer,
                 batch,
                 composite,
                 scene,
                 background,
                 dimensions.width,
                 dimensions.height);
    SDL_Surface* surface = SDL_CreateRGBSurfaceWithFormat(
        0, dimensions.width, dimensions.height, 32, SDL_PIXELFORMAT_ARGB8888);
    if (surface == nullptr)
    {
        SDL_SetRenderTarget(renderer, nullptr);
        SDL_DestroyTexture(target);
        throw std::runtime_error{std::string{"capture surface creation failed: "} + SDL_GetError()};
    }

    if (SDL_RenderReadPixels(renderer,
                             nullptr,
                             SDL_PIXELFORMAT_ARGB8888,
                             surface->pixels,
                             surface->pitch) != 0)
    {
        const std::string error = SDL_GetError();
        SDL_FreeSurface(surface);
        SDL_SetRenderTarget(renderer, nullptr);
        SDL_DestroyTexture(target);
        throw std::runtime_error{"capture read failed: " + error};
    }

    if (SDL_SaveBMP(surface, path.string().c_str()) != 0)
    {
        const std::string error = SDL_GetError();
        SDL_FreeSurface(surface);
        SDL_SetRenderTarget(renderer, nullptr);
        SDL_DestroyTexture(target);
        throw std::runtime_error{"capture write failed: " + error};
    }

    SDL_FreeSurface(surface);
    SDL_SetRenderTarget(renderer, nullptr);
    SDL_DestroyTexture(target);
}

std::filesystem::path source_path(const char* executable)
{
    return std::filesystem::absolute(std::filesystem::path{executable}).parent_path() /
           "blaine-wordmark-source.png";
}

}

int main(int argc, char** argv)
{
    try
    {
        blaine::demo::DensityMode mode = blaine::demo::DensityMode::adaptive;
        std::filesystem::path capture_path;
        Dimensions capture_dimensions{default_window_width, default_window_height};
        double capture_time_seconds = 5.0;

        for (int index = 1; index < argc; ++index)
        {
            const std::string_view argument{argv[index]};
            if (argument == "--mode" && index + 1 < argc)
            {
                const std::string_view value{argv[++index]};
                if (value == "literal")
                {
                    mode = blaine::demo::DensityMode::literal;
                }
                else if (value == "adaptive")
                {
                    mode = blaine::demo::DensityMode::adaptive;
                }
                else
                {
                    throw std::invalid_argument{"mode must be literal or adaptive"};
                }
            }
            else if (argument == "--capture" && index + 1 < argc)
            {
                capture_path = argv[++index];
            }
            else if (argument == "--capture-size" && index + 1 < argc)
            {
                capture_dimensions = parse_dimensions(argv[++index]);
            }
            else if (argument == "--capture-time" && index + 1 < argc)
            {
                capture_time_seconds = parse_capture_time(argv[++index]);
            }
            else if (argument == "--help")
            {
                std::cout << "Usage: blaine-wordmark-demo [--mode literal|adaptive] "
                             "[--capture screenshot.bmp] [--capture-size WIDTHxHEIGHT] "
                             "[--capture-time SECONDS]\n"
                          << "Default window: 1280x800. Controls: R or Space restarts; "
                             "F11 toggles fullscreen; Escape or Q exits.\n";
                return 0;
            }
            else
            {
                throw std::invalid_argument{"unknown or incomplete command-line argument"};
            }
        }

        const blaine::demo::SourceImage image =
            blaine::demo::SourceImage::load_png(source_path(argv[0]));
        const blaine::demo::WordmarkTargets targets =
            blaine::demo::WordmarkTargets::derive(image, mode);
        blaine::demo::WordmarkScene scene{targets};

        SdlSession session;
        WindowAndRenderer display;
        SDL_Renderer* renderer = display.renderer();
        CircleBatch batch{renderer};
        CleanComposite composite{renderer, image};

        bool running = true;
        bool captured = false;
        bool reported_drawable = false;
        std::uint64_t previous_counter = SDL_GetPerformanceCounter();
        const std::uint64_t start_counter = previous_counter;
        const double counter_frequency = static_cast<double>(SDL_GetPerformanceFrequency());
        std::size_t frame_count = 0;
        double maximum_frame_milliseconds = 0.0;

        std::cout << "mode=" << mode_name(mode)
                  << " source=" << image.width() << 'x' << image.height()
                  << " particles=" << scene.particle_count()
                  << " seed=" << blaine::demo::WordmarkScene::default_seed << '\n';

        while (running)
        {
            SDL_Event event;
            while (SDL_PollEvent(&event) != 0)
            {
                if (event.type == SDL_QUIT)
                {
                    running = false;
                }
                else if (event.type == SDL_KEYDOWN)
                {
                    const SDL_Keycode key = event.key.keysym.sym;
                    if (key == SDLK_ESCAPE || key == SDLK_q)
                    {
                        running = false;
                    }
                    else if (key == SDLK_r || key == SDLK_SPACE)
                    {
                        scene.restart();
                        std::cout << "wordmark replay restarted\n";
                    }
                    else if (key == SDLK_F11)
                    {
                        display.toggle_fullscreen();
                    }
                }
            }

            const std::uint64_t current_counter = SDL_GetPerformanceCounter();
            const double unbounded_timestep =
                static_cast<double>(current_counter - previous_counter) / counter_frequency;
            const double timestep = std::min(0.05, unbounded_timestep);
            previous_counter = current_counter;
            maximum_frame_milliseconds =
                std::max(maximum_frame_milliseconds, unbounded_timestep * 1000.0);
            scene.update(timestep);

            int drawable_width = 0;
            int drawable_height = 0;
            if (SDL_GetRendererOutputSize(renderer, &drawable_width, &drawable_height) != 0 ||
                drawable_width <= 0 || drawable_height <= 0)
            {
                throw std::runtime_error{std::string{"drawable-size query failed: "} + SDL_GetError()};
            }
            if (!reported_drawable)
            {
                std::cout << "drawable=" << drawable_width << 'x' << drawable_height << '\n';
                reported_drawable = true;
            }

            render_scene(renderer,
                         batch,
                         composite,
                         scene,
                         targets.background(),
                         drawable_width,
                         drawable_height);

            if (!capture_path.empty() && !captured &&
                scene.elapsed_seconds() >= capture_time_seconds)
            {
                scene.restart();
                scene.update(capture_time_seconds);
                save_capture(renderer,
                             batch,
                             composite,
                             scene,
                             targets.background(),
                             capture_path,
                             capture_dimensions);
                captured = true;
                std::cout << "capture=" << capture_path.string()
                          << " size=" << capture_dimensions.width << 'x'
                          << capture_dimensions.height
                          << " time=" << capture_time_seconds << '\n';
            }

            SDL_RenderPresent(renderer);
            ++frame_count;
            if (captured)
            {
                running = false;
            }
        }

        const double total_seconds =
            static_cast<double>(SDL_GetPerformanceCounter() - start_counter) / counter_frequency;
        const double average_frame_milliseconds =
            frame_count == 0 ? 0.0 : total_seconds * 1000.0 / static_cast<double>(frame_count);
        std::cout << std::fixed << std::setprecision(3)
                  << "frames=" << frame_count
                  << " average_frame_ms=" << average_frame_milliseconds
                  << " max_frame_ms=" << maximum_frame_milliseconds
                  << " maximum_particle_draw_submissions=2"
                  << " clean_composite_submissions=1"
                  << " settled_draw_submissions=1\n"
                  << "wordmark demo exited cleanly\n";
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "wordmark demo failure: " << error.what() << '\n';
        return 1;
    }
}
