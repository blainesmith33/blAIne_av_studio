#pragma once

#include <blaine/particles/particle_system.hpp>

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <vector>

namespace blaine::demo
{

struct RgbaPixel
{
    std::uint8_t red{};
    std::uint8_t green{};
    std::uint8_t blue{};
    std::uint8_t alpha{};

    [[nodiscard]] bool operator==(const RgbaPixel&) const noexcept = default;
};

class SourceImage
{
public:
    [[nodiscard]] static SourceImage load_png(const std::filesystem::path& path);

    SourceImage(std::size_t width, std::size_t height, std::vector<RgbaPixel> pixels);

    [[nodiscard]] std::size_t width() const noexcept;
    [[nodiscard]] std::size_t height() const noexcept;
    [[nodiscard]] const std::vector<RgbaPixel>& pixels() const noexcept;
    [[nodiscard]] const RgbaPixel& pixel(std::size_t x, std::size_t y) const;

private:
    std::size_t width_{};
    std::size_t height_{};
    std::vector<RgbaPixel> pixels_;
};

enum class DensityMode
{
    literal,
    adaptive,
};

struct ImageTarget
{
    float normalized_x{};
    float normalized_y{};
    RgbaPixel color{};
    bool cyan_region{};
};

class WordmarkTargets
{
public:
    static constexpr std::uint8_t meaningful_alpha_minimum = 16;
    static constexpr int background_distance_minimum = 16;

    [[nodiscard]] static WordmarkTargets derive(const SourceImage& image, DensityMode mode);

    [[nodiscard]] std::size_t source_width() const noexcept;
    [[nodiscard]] std::size_t source_height() const noexcept;
    [[nodiscard]] DensityMode mode() const noexcept;
    [[nodiscard]] std::size_t sampling_step() const noexcept;
    [[nodiscard]] const RgbaPixel& background() const noexcept;
    [[nodiscard]] const std::vector<ImageTarget>& targets() const noexcept;

private:
    std::size_t source_width_{};
    std::size_t source_height_{};
    DensityMode mode_{DensityMode::literal};
    std::size_t sampling_step_{1};
    RgbaPixel background_{};
    std::vector<ImageTarget> targets_;
};

struct Placement
{
    float left{};
    float top{};
    float width{};
    float height{};
    float source_pixel_scale{};
};

[[nodiscard]] Placement aspect_fit(std::size_t source_width,
                                   std::size_t source_height,
                                   float viewport_width,
                                   float viewport_height);

struct DrawColor
{
    std::uint8_t red{};
    std::uint8_t green{};
    std::uint8_t blue{};
    std::uint8_t alpha{};

    [[nodiscard]] bool operator==(const DrawColor&) const noexcept = default;
};

struct DrawParticle
{
    float x{};
    float y{};
    float radius{};
    DrawColor color{};
    bool glow{};
};

class WordmarkScene
{
public:
    static constexpr std::uint64_t default_seed = 0x626c41496e65ULL;

    explicit WordmarkScene(const WordmarkTargets& targets,
                           std::uint64_t seed = default_seed);

    void restart();
    void update(double timestep_seconds);

    [[nodiscard]] std::vector<DrawParticle> draw_data(float viewport_width,
                                                      float viewport_height) const;
    [[nodiscard]] double clean_composite_opacity() const noexcept;
    [[nodiscard]] double particle_opacity() const noexcept;
    [[nodiscard]] bool assembled() const noexcept;
    [[nodiscard]] double elapsed_seconds() const noexcept;
    [[nodiscard]] std::size_t particle_count() const noexcept;
    [[nodiscard]] DensityMode mode() const noexcept;

private:
    struct Point
    {
        float x{};
        float y{};
    };

    struct Target
    {
        ImageTarget image{};
    };

    blaine::particles::ParticleSystem particle_core_;
    std::size_t source_width_{};
    std::size_t source_height_{};
    DensityMode mode_{DensityMode::literal};
    std::vector<Target> targets_;
    std::vector<Point> starts_;
    std::vector<Point> arcs_;
};

}
