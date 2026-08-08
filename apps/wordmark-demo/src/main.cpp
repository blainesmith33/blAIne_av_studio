#include <blaine/demo/wordmark_scene.hpp>

#include <SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace
{

constexpr int viewport_width = 960;
constexpr int viewport_height = 540;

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
        window_ = SDL_CreateWindow("blAIne Wordmark Particle Proof",
                                   SDL_WINDOWPOS_CENTERED,
                                   SDL_WINDOWPOS_CENTERED,
                                   viewport_width,
                                   viewport_height,
                                   SDL_WINDOW_SHOWN | SDL_WINDOW_ALLOW_HIGHDPI);
        if (window_ == nullptr)
        {
            throw std::runtime_error{std::string{"window creation failed: "} + SDL_GetError()};
        }

        renderer_ = SDL_CreateRenderer(
            window_, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
        if (renderer_ == nullptr)
        {
            renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_SOFTWARE);
        }
        if (renderer_ == nullptr)
        {
            throw std::runtime_error{std::string{"renderer creation failed: "} + SDL_GetError()};
        }

        SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND);
        SDL_RenderSetLogicalSize(renderer_, viewport_width, viewport_height);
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

private:
    SDL_Window* window_{};
    SDL_Renderer* renderer_{};
};

void draw_circle(SDL_Renderer* renderer, int center_x, int center_y, int radius)
{
    for (int y = -radius; y <= radius; ++y)
    {
        const int width = static_cast<int>(
            std::floor(std::sqrt(static_cast<double>(radius * radius - y * y))));
        SDL_RenderDrawLine(renderer, center_x - width, center_y + y, center_x + width, center_y + y);
    }
}

void render_scene(SDL_Renderer* renderer, const std::vector<blaine::demo::DrawParticle>& particles)
{
    SDL_SetRenderDrawColor(renderer, 5, 9, 17, 255);
    SDL_RenderClear(renderer);

    for (const blaine::demo::DrawParticle& particle : particles)
    {
        if (!particle.glow)
        {
            continue;
        }

        SDL_SetRenderDrawColor(renderer, 16, 145, 255, 18);
        draw_circle(renderer,
                    static_cast<int>(std::lround(particle.x)),
                    static_cast<int>(std::lround(particle.y)),
                    std::max(3, static_cast<int>(std::lround(particle.radius * 3.5F))));
    }

    for (const blaine::demo::DrawParticle& particle : particles)
    {
        SDL_SetRenderDrawColor(renderer,
                               particle.color.red,
                               particle.color.green,
                               particle.color.blue,
                               particle.color.alpha);
        draw_circle(renderer,
                    static_cast<int>(std::lround(particle.x)),
                    static_cast<int>(std::lround(particle.y)),
                    std::max(1, static_cast<int>(std::lround(particle.radius))));
    }
}

void save_screenshot(SDL_Renderer* renderer, const std::filesystem::path& path)
{
    SDL_Surface* surface = SDL_CreateRGBSurfaceWithFormat(
        0, viewport_width, viewport_height, 32, SDL_PIXELFORMAT_ARGB8888);
    if (surface == nullptr)
    {
        throw std::runtime_error{std::string{"screenshot surface creation failed: "} +
                                 SDL_GetError()};
    }

    const int read_result = SDL_RenderReadPixels(renderer,
                                                  nullptr,
                                                  SDL_PIXELFORMAT_ARGB8888,
                                                  surface->pixels,
                                                  surface->pitch);
    if (read_result != 0)
    {
        const std::string error = SDL_GetError();
        SDL_FreeSurface(surface);
        throw std::runtime_error{std::string{"screenshot read failed: "} + error};
    }

    if (SDL_SaveBMP(surface, path.string().c_str()) != 0)
    {
        const std::string error = SDL_GetError();
        SDL_FreeSurface(surface);
        throw std::runtime_error{std::string{"screenshot write failed: "} + error};
    }

    SDL_FreeSurface(surface);
}

std::filesystem::path mask_path(const char* executable)
{
    return std::filesystem::absolute(std::filesystem::path{executable}).parent_path() /
           "blaine-wordmark.mask";
}

}

int main(int argc, char** argv)
{
    try
    {
        std::filesystem::path capture_path;
        for (int index = 1; index < argc; ++index)
        {
            const std::string_view argument{argv[index]};
            if (argument == "--capture" && index + 1 < argc)
            {
                capture_path = argv[++index];
            }
            else if (argument == "--help")
            {
                std::cout << "Usage: blaine-wordmark-demo [--capture screenshot.bmp]\n"
                          << "Controls: R or Space restarts; Escape or Q exits.\n";
                return 0;
            }
            else
            {
                throw std::invalid_argument{"unknown or incomplete command-line argument"};
            }
        }

        std::ifstream mask_file{mask_path(argv[0])};
        if (!mask_file)
        {
            throw std::runtime_error{"unable to open the provisional blAIne wordmark mask"};
        }

        const blaine::demo::WordmarkMask mask = blaine::demo::WordmarkMask::parse(mask_file);
        blaine::demo::WordmarkScene scene{
            mask, static_cast<float>(viewport_width), static_cast<float>(viewport_height)};

        SdlSession session;
        WindowAndRenderer display;
        SDL_Renderer* renderer = display.renderer();

        bool running = true;
        bool captured = false;
        std::uint64_t previous_counter = SDL_GetPerformanceCounter();
        const double counter_frequency = static_cast<double>(SDL_GetPerformanceFrequency());

        std::cout << "wordmark=blAIne particles=" << scene.particle_count()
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
                }
            }

            const std::uint64_t current_counter = SDL_GetPerformanceCounter();
            const double timestep = std::min(
                0.05,
                static_cast<double>(current_counter - previous_counter) / counter_frequency);
            previous_counter = current_counter;
            scene.update(timestep);

            render_scene(renderer, scene.draw_data());

            if (!capture_path.empty() && !captured &&
                scene.assembled() && scene.elapsed_seconds() >= 5.0)
            {
                save_screenshot(renderer, capture_path);
                captured = true;
                std::cout << "assembled screenshot captured\n";
            }

            SDL_RenderPresent(renderer);

            if (captured)
            {
                running = false;
            }
        }

        std::cout << "wordmark demo exited cleanly\n";
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "wordmark demo failure: " << error.what() << '\n';
        return 1;
    }
}
