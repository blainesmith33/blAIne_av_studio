#pragma once

#include <SDL.h>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>

namespace blaine::exporter
{

class SdlSession
{
public:
    SdlSession()
    {
        if (SDL_Init(SDL_INIT_VIDEO) != 0)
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

class SoftwareCanvas
{
public:
    SoftwareCanvas(int width, int height)
        : width_{width},
          height_{height}
    {
        surface_ = SDL_CreateRGBSurfaceWithFormat(
            0, width_, height_, 32, SDL_PIXELFORMAT_RGBA32);
        if (surface_ == nullptr)
        {
            throw std::runtime_error{std::string{"export surface creation failed: "} +
                                     SDL_GetError()};
        }
        renderer_ = SDL_CreateSoftwareRenderer(surface_);
        if (renderer_ == nullptr)
        {
            const std::string error = SDL_GetError();
            SDL_FreeSurface(surface_);
            surface_ = nullptr;
            throw std::runtime_error{"software renderer creation failed: " + error};
        }
        SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND);
    }

    ~SoftwareCanvas()
    {
        if (renderer_ != nullptr)
        {
            SDL_DestroyRenderer(renderer_);
        }
        if (surface_ != nullptr)
        {
            SDL_FreeSurface(surface_);
        }
    }

    SoftwareCanvas(const SoftwareCanvas&) = delete;
    SoftwareCanvas& operator=(const SoftwareCanvas&) = delete;

    [[nodiscard]] SDL_Renderer* renderer() const noexcept
    {
        return renderer_;
    }

    void write_frame(std::ofstream& output)
    {
        SDL_RenderPresent(renderer_);
        if (SDL_MUSTLOCK(surface_) && SDL_LockSurface(surface_) != 0)
        {
            throw std::runtime_error{std::string{"export surface lock failed: "} + SDL_GetError()};
        }

        const auto* row = static_cast<const std::uint8_t*>(surface_->pixels);
        const std::size_t row_bytes = static_cast<std::size_t>(width_) * 4U;
        for (int y = 0; y < height_; ++y)
        {
            output.write(reinterpret_cast<const char*>(row),
                         static_cast<std::streamsize>(row_bytes));
            row += surface_->pitch;
        }

        if (SDL_MUSTLOCK(surface_))
        {
            SDL_UnlockSurface(surface_);
        }
        if (!output)
        {
            throw std::runtime_error{"raw-frame write failed"};
        }
    }

private:
    int width_{};
    int height_{};
    SDL_Surface* surface_{};
    SDL_Renderer* renderer_{};
};

inline std::size_t parse_positive_size(const char* text, const char* label)
{
    std::size_t consumed = 0;
    const unsigned long long value = std::stoull(text, &consumed);
    if (text[consumed] != '\0' || value == 0)
    {
        throw std::invalid_argument{std::string{label} + " must be a positive integer"};
    }
    return static_cast<std::size_t>(value);
}

inline std::ofstream open_raw_output(const char* path)
{
    std::ofstream output{path, std::ios::binary | std::ios::trunc};
    if (!output)
    {
        throw std::runtime_error{std::string{"unable to create raw export: "} + path};
    }
    return output;
}

}
