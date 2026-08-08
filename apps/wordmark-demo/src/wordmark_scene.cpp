#include <blaine/demo/wordmark_scene.hpp>

#include <algorithm>
#include <cmath>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace blaine::demo
{
namespace
{

constexpr std::size_t subdivisions = 3;
constexpr double assembly_seconds = 4.0;
constexpr double fade_seconds = 0.65;
constexpr double pi = 3.14159265358979323846;

class StableRandom
{
public:
    explicit StableRandom(std::uint64_t seed)
        : state_{seed}
    {
    }

    [[nodiscard]] std::uint64_t next() noexcept
    {
        state_ += 0x9e3779b97f4a7c15ULL;
        std::uint64_t value = state_;
        value = (value ^ (value >> 30U)) * 0xbf58476d1ce4e5b9ULL;
        value = (value ^ (value >> 27U)) * 0x94d049bb133111ebULL;
        return value ^ (value >> 31U);
    }

    [[nodiscard]] double unit() noexcept
    {
        return static_cast<double>(next() >> 11U) * (1.0 / 9007199254740992.0);
    }

private:
    std::uint64_t state_;
};

std::vector<std::string> split_row(const std::string& line)
{
    std::istringstream stream{line};
    std::vector<std::string> glyphs;
    std::string glyph;
    while (stream >> glyph)
    {
        glyphs.push_back(glyph);
    }
    return glyphs;
}

double smoothstep(double value) noexcept
{
    const double bounded = std::clamp(value, 0.0, 1.0);
    return bounded * bounded * (3.0 - 2.0 * bounded);
}

std::uint8_t alpha_byte(double value) noexcept
{
    const double bounded = std::clamp(value, 0.0, 1.0);
    return static_cast<std::uint8_t>(std::lround(bounded * 255.0));
}

}

WordmarkMask WordmarkMask::parse(std::istream& input)
{
    WordmarkMask mask;
    std::vector<std::vector<std::string>> rows;
    std::string line;

    while (std::getline(input, line))
    {
        if (line.starts_with("; wordmark="))
        {
            mask.wordmark_ = line.substr(std::string{"; wordmark="}.size());
            continue;
        }

        if (line.empty() || line.front() == ';')
        {
            continue;
        }

        std::vector<std::string> glyphs = split_row(line);
        if (!glyphs.empty())
        {
            rows.push_back(std::move(glyphs));
        }
    }

    if (mask.wordmark_ != "blAIne")
    {
        throw std::invalid_argument{"wordmark mask must identify blAIne"};
    }

    if (rows.empty())
    {
        throw std::invalid_argument{"wordmark mask has no pixel rows"};
    }

    const std::size_t glyph_count = rows.front().size();
    if (glyph_count == 0)
    {
        throw std::invalid_argument{"wordmark mask has no glyphs"};
    }

    std::vector<std::size_t> glyph_widths;
    glyph_widths.reserve(glyph_count);
    for (const std::string& glyph : rows.front())
    {
        glyph_widths.push_back(glyph.size());
    }

    for (std::size_t row_index = 0; row_index < rows.size(); ++row_index)
    {
        const std::vector<std::string>& glyphs = rows[row_index];
        if (glyphs.size() != glyph_count)
        {
            throw std::invalid_argument{"wordmark mask glyph count differs between rows"};
        }

        std::size_t column_offset = 0;
        for (std::size_t glyph_index = 0; glyph_index < glyphs.size(); ++glyph_index)
        {
            const std::string& glyph = glyphs[glyph_index];
            if (glyph.size() != glyph_widths[glyph_index])
            {
                throw std::invalid_argument{"wordmark mask glyph width differs between rows"};
            }

            for (std::size_t column = 0; column < glyph.size(); ++column)
            {
                const char value = glyph[column];
                if (value == '#')
                {
                    mask.cells_.push_back(
                        MaskCell{column_offset + column, row_index, WordmarkColor::pale});
                }
                else if (value == '@')
                {
                    mask.cells_.push_back(
                        MaskCell{column_offset + column, row_index, WordmarkColor::cyan});
                }
                else if (value != '.')
                {
                    throw std::invalid_argument{"wordmark mask contains an unsupported character"};
                }
            }

            column_offset += glyph.size();
            if (glyph_index + 1 < glyphs.size())
            {
                ++column_offset;
            }
        }

        if (row_index == 0)
        {
            mask.width_ = column_offset;
        }
        else if (column_offset != mask.width_)
        {
            throw std::invalid_argument{"wordmark mask row width differs"};
        }
    }

    if (mask.cells_.empty())
    {
        throw std::invalid_argument{"wordmark mask has no particle targets"};
    }

    mask.height_ = rows.size();
    return mask;
}

const std::string& WordmarkMask::wordmark() const noexcept
{
    return wordmark_;
}

std::size_t WordmarkMask::width() const noexcept
{
    return width_;
}

std::size_t WordmarkMask::height() const noexcept
{
    return height_;
}

const std::vector<MaskCell>& WordmarkMask::cells() const noexcept
{
    return cells_;
}

WordmarkScene::WordmarkScene(const WordmarkMask& mask,
                             float viewport_width,
                             float viewport_height,
                             std::uint64_t seed)
    : particle_core_{blaine::particles::EmitterConfig{
          .initial_particle = blaine::particles::Particle{
              .lifetime_seconds = 3600.0,
          },
          .particles_per_second = 0.0,
          .max_particles = mask.cells().size() * subdivisions * subdivisions,
      }}
{
    if (!std::isfinite(viewport_width) || !std::isfinite(viewport_height) ||
        viewport_width <= 0.0F || viewport_height <= 0.0F)
    {
        throw std::invalid_argument{"wordmark viewport must be finite and positive"};
    }

    const float horizontal_scale = (viewport_width - 100.0F) / static_cast<float>(mask.width());
    const float vertical_scale = (viewport_height - 180.0F) / static_cast<float>(mask.height());
    const float cell_scale = std::max(1.0F, std::min(horizontal_scale, vertical_scale));
    const float mark_width = static_cast<float>(mask.width()) * cell_scale;
    const float mark_height = static_cast<float>(mask.height()) * cell_scale;
    const float left = (viewport_width - mark_width) * 0.5F;
    const float top = (viewport_height - mark_height) * 0.5F;

    targets_.reserve(mask.cells().size() * subdivisions * subdivisions);
    for (const MaskCell& cell : mask.cells())
    {
        for (std::size_t y = 0; y < subdivisions; ++y)
        {
            for (std::size_t x = 0; x < subdivisions; ++x)
            {
                const float sub_x = static_cast<float>(x + 1) /
                                    static_cast<float>(subdivisions + 1);
                const float sub_y = static_cast<float>(y + 1) /
                                    static_cast<float>(subdivisions + 1);
                targets_.push_back(Target{
                    .position = Point{
                        left + (static_cast<float>(cell.column) + sub_x) * cell_scale,
                        top + (static_cast<float>(cell.row) + sub_y) * cell_scale,
                    },
                    .color = cell.color,
                });
            }
        }
    }

    StableRandom random{seed};
    for (std::size_t index = targets_.size(); index > 1; --index)
    {
        const std::size_t swap_index = static_cast<std::size_t>(random.next() % index);
        std::swap(targets_[index - 1], targets_[swap_index]);
    }

    starts_.reserve(targets_.size());
    arcs_.reserve(targets_.size());
    constexpr float margin = 24.0F;
    for (std::size_t index = 0; index < targets_.size(); ++index)
    {
        const std::uint64_t edge = random.next() % 4U;
        const float across = static_cast<float>(random.unit());
        Point start;
        if (edge == 0U)
        {
            start = Point{margin + across * (viewport_width - 2.0F * margin), margin};
        }
        else if (edge == 1U)
        {
            start = Point{viewport_width - margin,
                          margin + across * (viewport_height - 2.0F * margin)};
        }
        else if (edge == 2U)
        {
            start = Point{margin + across * (viewport_width - 2.0F * margin),
                          viewport_height - margin};
        }
        else
        {
            start = Point{margin,
                          margin + across * (viewport_height - 2.0F * margin)};
        }
        starts_.push_back(start);

        arcs_.push_back(Point{
            static_cast<float>((random.unit() * 2.0 - 1.0) * 85.0),
            static_cast<float>((random.unit() * 2.0 - 1.0) * 85.0),
        });
    }

    restart();
}

void WordmarkScene::restart()
{
    particle_core_.clear();
    for (std::size_t index = 0; index < targets_.size(); ++index)
    {
        if (!particle_core_.spawn())
        {
            throw std::logic_error{"particle core capacity rejected a wordmark target"};
        }
    }
}

void WordmarkScene::update(double timestep_seconds)
{
    particle_core_.update(timestep_seconds);
}

std::vector<DrawParticle> WordmarkScene::draw_data() const
{
    const double elapsed = elapsed_seconds();
    const double progress = smoothstep(elapsed / assembly_seconds);
    const double fade = smoothstep(elapsed / fade_seconds);
    const double arc_strength = std::sin(pi * progress);
    const std::uint8_t alpha = alpha_byte(0.18 + 0.82 * fade);

    std::vector<DrawParticle> result;
    result.reserve(targets_.size());
    for (std::size_t index = 0; index < targets_.size(); ++index)
    {
        const Point& start = starts_[index];
        const Target& target = targets_[index];
        const Point& arc = arcs_[index];
        const bool cyan = target.color == WordmarkColor::cyan;

        result.push_back(DrawParticle{
            .x = static_cast<float>(start.x + (target.position.x - start.x) * progress +
                                    arc.x * arc_strength),
            .y = static_cast<float>(start.y + (target.position.y - start.y) * progress +
                                    arc.y * arc_strength),
            .radius = static_cast<float>(1.2 + 0.9 * progress),
            .color = cyan ? DrawColor{36, 203, 255, alpha}
                          : DrawColor{220, 228, 236, alpha},
            .glow = cyan,
        });
    }

    return result;
}

bool WordmarkScene::assembled() const noexcept
{
    return elapsed_seconds() >= assembly_seconds;
}

double WordmarkScene::elapsed_seconds() const noexcept
{
    const auto particles = particle_core_.particles();
    return particles.empty() ? 0.0 : particles.front().age_seconds;
}

std::size_t WordmarkScene::particle_count() const noexcept
{
    return particle_core_.particle_count();
}

}
