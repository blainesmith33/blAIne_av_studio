#include "raw_export_common.hpp"

#include <blaine/demo/wordmark_scene.hpp>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace
{

constexpr int width = 960;
constexpr int height = 540;

void draw_circle(SDL_Renderer* renderer, int center_x, int center_y, int radius)
{
    for (int y = -radius; y <= radius; ++y)
    {
        const int half_width = static_cast<int>(
            std::floor(std::sqrt(static_cast<double>(radius * radius - y * y))));
        SDL_RenderDrawLine(renderer,
                           center_x - half_width,
                           center_y + y,
                           center_x + half_width,
                           center_y + y);
    }
}

void render(SDL_Renderer* renderer,
            const std::vector<blaine::demo::DrawParticle>& particles)
{
    SDL_SetRenderDrawColor(renderer, 5, 9, 17, 255);
    SDL_RenderClear(renderer);

    for (const auto& particle : particles)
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

    for (const auto& particle : particles)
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

}

int main(int argc, char** argv)
{
    try
    {
        if (argc != 5)
        {
            throw std::invalid_argument{"usage: export_mask_raw MASK RAW FRAME_COUNT FPS"};
        }
        const std::size_t frame_count =
            blaine::exporter::parse_positive_size(argv[3], "frame count");
        const std::size_t fps = blaine::exporter::parse_positive_size(argv[4], "fps");

        std::ifstream mask_file{argv[1]};
        if (!mask_file)
        {
            throw std::runtime_error{"unable to open historical wordmark mask"};
        }
        const auto mask = blaine::demo::WordmarkMask::parse(mask_file);
        blaine::demo::WordmarkScene scene{
            mask, static_cast<float>(width), static_cast<float>(height)};

        blaine::exporter::SdlSession session;
        blaine::exporter::SoftwareCanvas canvas{width, height};
        std::ofstream output = blaine::exporter::open_raw_output(argv[2]);
        for (std::size_t frame = 0; frame < frame_count; ++frame)
        {
            const double time = static_cast<double>(frame) / static_cast<double>(fps);
            scene.update(time - scene.elapsed_seconds());
            render(canvas.renderer(), scene.draw_data());
            canvas.write_frame(output);
        }
        std::cerr << "exported mask frames=" << frame_count
                  << " particles=" << scene.particle_count() << '\n';
        return EXIT_SUCCESS;
    }
    catch (const std::exception& error)
    {
        std::cerr << "mask raw export failure: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
