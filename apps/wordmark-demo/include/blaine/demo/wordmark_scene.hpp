#pragma once

#include <blaine/particles/particle_system.hpp>

#include <cstddef>
#include <cstdint>
#include <istream>
#include <string>
#include <vector>

namespace blaine::demo
{

enum class WordmarkColor
{
    pale,
    cyan,
};

struct MaskCell
{
    std::size_t column{};
    std::size_t row{};
    WordmarkColor color{WordmarkColor::pale};
};

class WordmarkMask
{
public:
    [[nodiscard]] static WordmarkMask parse(std::istream& input);

    [[nodiscard]] const std::string& wordmark() const noexcept;
    [[nodiscard]] std::size_t width() const noexcept;
    [[nodiscard]] std::size_t height() const noexcept;
    [[nodiscard]] const std::vector<MaskCell>& cells() const noexcept;

private:
    std::string wordmark_;
    std::size_t width_{};
    std::size_t height_{};
    std::vector<MaskCell> cells_;
};

struct DrawColor
{
    std::uint8_t red{};
    std::uint8_t green{};
    std::uint8_t blue{};
    std::uint8_t alpha{};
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

    WordmarkScene(const WordmarkMask& mask,
                  float viewport_width,
                  float viewport_height,
                  std::uint64_t seed = default_seed);

    void restart();
    void update(double timestep_seconds);

    [[nodiscard]] std::vector<DrawParticle> draw_data() const;
    [[nodiscard]] bool assembled() const noexcept;
    [[nodiscard]] double elapsed_seconds() const noexcept;
    [[nodiscard]] std::size_t particle_count() const noexcept;

private:
    struct Point
    {
        float x{};
        float y{};
    };

    struct Target
    {
        Point position{};
        WordmarkColor color{WordmarkColor::pale};
    };

    blaine::particles::ParticleSystem particle_core_;
    std::vector<Target> targets_;
    std::vector<Point> starts_;
    std::vector<Point> arcs_;
};

}
