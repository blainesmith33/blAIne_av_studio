#include <blaine/demo/wordmark_scene.hpp>

#include <png.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>

namespace blaine::demo
{
namespace
{

constexpr double assembly_seconds = 4.0;
constexpr double fade_seconds = 0.65;
constexpr double clean_reveal_start_seconds = 3.15;
constexpr double clean_reveal_seconds = assembly_seconds - clean_reveal_start_seconds;
constexpr double pi = 3.14159265358979323846;
constexpr float artwork_fill = 0.90F;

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

double smoothstep(double value) noexcept
{
    const double bounded = std::clamp(value, 0.0, 1.0);
    return bounded * bounded * (3.0 - 2.0 * bounded);
}

std::uint8_t scaled_alpha(std::uint8_t source_alpha, double opacity) noexcept
{
    const double bounded = std::clamp(opacity, 0.0, 1.0);
    return static_cast<std::uint8_t>(
        std::lround(static_cast<double>(source_alpha) * bounded));
}

int background_distance(const RgbaPixel& pixel, const RgbaPixel& background) noexcept
{
    const int red = std::abs(static_cast<int>(pixel.red) - static_cast<int>(background.red));
    const int green = std::abs(static_cast<int>(pixel.green) - static_cast<int>(background.green));
    const int blue = std::abs(static_cast<int>(pixel.blue) - static_cast<int>(background.blue));
    return std::max({red, green, blue});
}

bool meaningful(const RgbaPixel& pixel, const RgbaPixel& background) noexcept
{
    return pixel.alpha >= WordmarkTargets::meaningful_alpha_minimum &&
           background_distance(pixel, background) >
               WordmarkTargets::background_distance_minimum;
}

bool cyan_region(const RgbaPixel& pixel) noexcept
{
    return static_cast<int>(pixel.blue) > static_cast<int>(pixel.red) + 20 &&
           static_cast<int>(pixel.green) > static_cast<int>(pixel.red) + 10;
}

RgbaPixel corner_average(const SourceImage& image)
{
    const std::array<RgbaPixel, 4> corners{
        image.pixel(0, 0),
        image.pixel(image.width() - 1, 0),
        image.pixel(0, image.height() - 1),
        image.pixel(image.width() - 1, image.height() - 1),
    };

    unsigned int red = 0;
    unsigned int green = 0;
    unsigned int blue = 0;
    unsigned int alpha = 0;
    for (const RgbaPixel& corner : corners)
    {
        red += corner.red;
        green += corner.green;
        blue += corner.blue;
        alpha += corner.alpha;
    }

    return RgbaPixel{
        static_cast<std::uint8_t>((red + 2U) / 4U),
        static_cast<std::uint8_t>((green + 2U) / 4U),
        static_cast<std::uint8_t>((blue + 2U) / 4U),
        static_cast<std::uint8_t>((alpha + 2U) / 4U),
    };
}

ImageTarget make_target(std::size_t x,
                        std::size_t y,
                        const RgbaPixel& pixel,
                        std::size_t width,
                        std::size_t height) noexcept
{
    return ImageTarget{
        (static_cast<float>(x) + 0.5F) / static_cast<float>(width),
        (static_cast<float>(y) + 0.5F) / static_cast<float>(height),
        pixel,
        cyan_region(pixel),
    };
}

}

SourceImage SourceImage::load_png(const std::filesystem::path& path)
{
    png_image image{};
    image.version = PNG_IMAGE_VERSION;
    const std::string path_text = path.string();
    if (png_image_begin_read_from_file(&image, path_text.c_str()) == 0)
    {
        const std::string message = image.message;
        png_image_free(&image);
        throw std::runtime_error{"PNG read failed: " + message};
    }

    image.format = PNG_FORMAT_RGBA;
    std::vector<png_byte> raw(PNG_IMAGE_SIZE(image));
    if (png_image_finish_read(&image, nullptr, raw.data(), 0, nullptr) == 0)
    {
        const std::string message = image.message;
        png_image_free(&image);
        throw std::runtime_error{"PNG decode failed: " + message};
    }

    const std::size_t width = image.width;
    const std::size_t height = image.height;
    png_image_free(&image);

    std::vector<RgbaPixel> pixels;
    pixels.reserve(width * height);
    for (std::size_t offset = 0; offset < raw.size(); offset += 4)
    {
        pixels.push_back(RgbaPixel{raw[offset], raw[offset + 1], raw[offset + 2], raw[offset + 3]});
    }

    return SourceImage{width, height, std::move(pixels)};
}

SourceImage::SourceImage(std::size_t width,
                         std::size_t height,
                         std::vector<RgbaPixel> pixels)
    : width_{width},
      height_{height},
      pixels_{std::move(pixels)}
{
    if (width_ == 0 || height_ == 0 ||
        width_ > std::numeric_limits<std::size_t>::max() / height_ ||
        pixels_.size() != width_ * height_)
    {
        throw std::invalid_argument{"source image dimensions and pixel count must agree"};
    }
}

std::size_t SourceImage::width() const noexcept
{
    return width_;
}

std::size_t SourceImage::height() const noexcept
{
    return height_;
}

const std::vector<RgbaPixel>& SourceImage::pixels() const noexcept
{
    return pixels_;
}

const RgbaPixel& SourceImage::pixel(std::size_t x, std::size_t y) const
{
    if (x >= width_ || y >= height_)
    {
        throw std::out_of_range{"source image pixel coordinate is out of range"};
    }
    return pixels_[y * width_ + x];
}

WordmarkTargets WordmarkTargets::derive(const SourceImage& image, DensityMode mode)
{
    WordmarkTargets result;
    result.source_width_ = image.width();
    result.source_height_ = image.height();
    result.mode_ = mode;
    result.sampling_step_ = mode == DensityMode::literal ? 1U : 2U;
    result.background_ = corner_average(image);

    for (std::size_t block_y = 0; block_y < image.height(); block_y += result.sampling_step_)
    {
        for (std::size_t block_x = 0; block_x < image.width(); block_x += result.sampling_step_)
        {
            const RgbaPixel* selected = nullptr;
            std::size_t selected_x = 0;
            std::size_t selected_y = 0;
            int selected_distance = -1;

            const std::size_t end_y = std::min(image.height(), block_y + result.sampling_step_);
            const std::size_t end_x = std::min(image.width(), block_x + result.sampling_step_);
            for (std::size_t y = block_y; y < end_y; ++y)
            {
                for (std::size_t x = block_x; x < end_x; ++x)
                {
                    const RgbaPixel& pixel = image.pixel(x, y);
                    if (!meaningful(pixel, result.background_))
                    {
                        continue;
                    }

                    const int distance = background_distance(pixel, result.background_);
                    if (distance > selected_distance)
                    {
                        selected = &pixel;
                        selected_x = x;
                        selected_y = y;
                        selected_distance = distance;
                    }
                }
            }

            if (selected != nullptr)
            {
                result.targets_.push_back(make_target(selected_x,
                                                      selected_y,
                                                      *selected,
                                                      image.width(),
                                                      image.height()));
            }
        }
    }

    if (result.targets_.empty())
    {
        throw std::invalid_argument{"source image contains no meaningful visible pixels"};
    }

    return result;
}

std::size_t WordmarkTargets::source_width() const noexcept
{
    return source_width_;
}

std::size_t WordmarkTargets::source_height() const noexcept
{
    return source_height_;
}

DensityMode WordmarkTargets::mode() const noexcept
{
    return mode_;
}

std::size_t WordmarkTargets::sampling_step() const noexcept
{
    return sampling_step_;
}

const RgbaPixel& WordmarkTargets::background() const noexcept
{
    return background_;
}

const std::vector<ImageTarget>& WordmarkTargets::targets() const noexcept
{
    return targets_;
}

Placement aspect_fit(std::size_t source_width,
                     std::size_t source_height,
                     float viewport_width,
                     float viewport_height)
{
    if (source_width == 0 || source_height == 0 ||
        !std::isfinite(viewport_width) || !std::isfinite(viewport_height) ||
        viewport_width <= 0.0F || viewport_height <= 0.0F)
    {
        throw std::invalid_argument{"source and viewport dimensions must be finite and positive"};
    }

    const float scale = std::min(
        viewport_width * artwork_fill / static_cast<float>(source_width),
        viewport_height * artwork_fill / static_cast<float>(source_height));
    const float placed_width = static_cast<float>(source_width) * scale;
    const float placed_height = static_cast<float>(source_height) * scale;
    return Placement{
        (viewport_width - placed_width) * 0.5F,
        (viewport_height - placed_height) * 0.5F,
        placed_width,
        placed_height,
        scale,
    };
}

WordmarkScene::WordmarkScene(const WordmarkTargets& targets, std::uint64_t seed)
    : particle_core_{blaine::particles::EmitterConfig{
          .initial_particle = blaine::particles::Particle{
              .lifetime_seconds = 3600.0,
          },
          .particles_per_second = 0.0,
          .max_particles = targets.targets().size(),
      }},
      source_width_{targets.source_width()},
      source_height_{targets.source_height()},
      mode_{targets.mode()}
{
    targets_.reserve(targets.targets().size());
    for (const ImageTarget& target : targets.targets())
    {
        targets_.push_back(Target{target});
    }

    StableRandom random{seed};
    for (std::size_t index = targets_.size(); index > 1; --index)
    {
        const std::size_t swap_index = static_cast<std::size_t>(random.next() % index);
        std::swap(targets_[index - 1], targets_[swap_index]);
    }

    starts_.reserve(targets_.size());
    arcs_.reserve(targets_.size());
    constexpr float margin = 0.025F;
    for (std::size_t index = 0; index < targets_.size(); ++index)
    {
        const std::uint64_t edge = random.next() % 4U;
        const float across = static_cast<float>(random.unit());
        Point start;
        if (edge == 0U)
        {
            start = Point{margin + across * (1.0F - 2.0F * margin), margin};
        }
        else if (edge == 1U)
        {
            start = Point{1.0F - margin, margin + across * (1.0F - 2.0F * margin)};
        }
        else if (edge == 2U)
        {
            start = Point{margin + across * (1.0F - 2.0F * margin), 1.0F - margin};
        }
        else
        {
            start = Point{margin, margin + across * (1.0F - 2.0F * margin)};
        }
        starts_.push_back(start);

        arcs_.push_back(Point{
            static_cast<float>((random.unit() * 2.0 - 1.0) * 0.075),
            static_cast<float>((random.unit() * 2.0 - 1.0) * 0.075),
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
            throw std::logic_error{"particle core capacity rejected an image-derived target"};
        }
    }
}

void WordmarkScene::update(double timestep_seconds)
{
    particle_core_.update(timestep_seconds);
}

std::vector<DrawParticle> WordmarkScene::draw_data(float viewport_width,
                                                   float viewport_height) const
{
    const Placement placement = aspect_fit(source_width_, source_height_, viewport_width, viewport_height);
    const double elapsed = elapsed_seconds();
    const double progress = smoothstep(elapsed / assembly_seconds);
    const double fade = smoothstep(elapsed / fade_seconds);
    const double arc_strength = std::sin(pi * progress);
    const double particle_visibility = particle_opacity();
    const double contour_scale = 1.0 - 0.35 * clean_composite_opacity();
    const float arc_scale = std::min(viewport_width, viewport_height);
    const float target_radius = mode_ == DensityMode::literal
                                    ? std::clamp(placement.source_pixel_scale * 0.43F, 0.75F, 3.0F)
                                    : std::clamp(placement.source_pixel_scale * 0.84F, 1.1F, 5.5F);

    std::vector<DrawParticle> result;
    result.reserve(targets_.size());
    for (std::size_t index = 0; index < targets_.size(); ++index)
    {
        const Point& start = starts_[index];
        const Target& target = targets_[index];
        const Point& arc = arcs_[index];
        const float start_x = start.x * viewport_width;
        const float start_y = start.y * viewport_height;
        const float target_x = placement.left + target.image.normalized_x * placement.width;
        const float target_y = placement.top + target.image.normalized_y * placement.height;

        const bool fully_settled = elapsed >= assembly_seconds;
        const float x = fully_settled
                            ? target_x
                            : static_cast<float>(start_x + (target_x - start_x) * progress +
                                                 arc.x * arc_scale * arc_strength);
        const float y = fully_settled
                            ? target_y
                            : static_cast<float>(start_y + (target_y - start_y) * progress +
                                                 arc.y * arc_scale * arc_strength);

        result.push_back(DrawParticle{
            x,
            y,
            static_cast<float>((0.65F + (target_radius - 0.65F) * progress) * contour_scale),
            DrawColor{
                target.image.color.red,
                target.image.color.green,
                target.image.color.blue,
                scaled_alpha(target.image.color.alpha,
                             (0.15 + 0.85 * fade) * particle_visibility),
            },
            target.image.cyan_region,
        });
    }

    return result;
}

double WordmarkScene::clean_composite_opacity() const noexcept
{
    return smoothstep(
        (elapsed_seconds() - clean_reveal_start_seconds) / clean_reveal_seconds);
}

double WordmarkScene::particle_opacity() const noexcept
{
    return 1.0 - clean_composite_opacity();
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

DensityMode WordmarkScene::mode() const noexcept
{
    return mode_;
}

}
