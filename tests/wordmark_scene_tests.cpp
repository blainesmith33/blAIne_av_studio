#include <blaine/demo/wordmark_scene.hpp>

#include <cmath>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace
{

using blaine::demo::DensityMode;
using blaine::demo::DrawParticle;
using blaine::demo::ImageTarget;
using blaine::demo::Placement;
using blaine::demo::RgbaPixel;
using blaine::demo::SourceImage;
using blaine::demo::WordmarkScene;
using blaine::demo::WordmarkTargets;

constexpr double tolerance = 1.0e-3;

void require(bool condition, std::string_view message)
{
    if (!condition)
    {
        throw std::runtime_error{std::string{message}};
    }
}

void require_close(double actual, double expected, std::string_view message)
{
    if (std::abs(actual - expected) > tolerance)
    {
        throw std::runtime_error{std::string{message}};
    }
}

SourceImage load_source()
{
    return SourceImage::load_png(BLAINE_WORDMARK_SOURCE_PATH);
}

void require_same_draw_data(const std::vector<DrawParticle>& first,
                            const std::vector<DrawParticle>& second)
{
    require(first.size() == second.size(), "draw particle counts differ");
    for (std::size_t index = 0; index < first.size(); ++index)
    {
        require_close(first[index].x, second[index].x, "draw x differs");
        require_close(first[index].y, second[index].y, "draw y differs");
        require_close(first[index].radius, second[index].radius, "draw radius differs");
        require(first[index].color == second[index].color, "draw color differs");
        require(first[index].glow == second[index].glow, "draw glow classification differs");
    }
}

void png_decode_and_source_characteristics_are_exact()
{
    const SourceImage image = load_source();
    require(image.width() == 3'840, "source PNG width changed");
    require(image.height() == 2'160, "source PNG height changed");
    require(image.pixels().size() == 8'294'400, "source PNG pixel count changed");
    require(image.pixel(0, 0) == RgbaPixel{5, 8, 12, 255},
            "source PNG top-left pixel changed");

    for (const RgbaPixel& pixel : image.pixels())
    {
        require(pixel.alpha == 255, "source PNG alpha characteristic changed");
    }
}

void literal_targets_are_per_meaningful_source_pixel()
{
    const SourceImage image = load_source();
    const WordmarkTargets literal = WordmarkTargets::derive(image, DensityMode::literal);
    require(literal.background() == RgbaPixel{5, 8, 12, 255},
            "four-corner background average changed");
    require(literal.sampling_step() == 1, "literal sampling step changed");
    require(literal.targets().size() == 981'222, "literal visible-pixel count changed");

    std::size_t cyan = 0;
    std::size_t primary_line = 0;
    std::size_t home_platform_line = 0;
    for (const ImageTarget& target : literal.targets())
    {
        const auto x = static_cast<std::size_t>(
            std::lround(target.normalized_x * static_cast<float>(image.width()) - 0.5F));
        const auto y = static_cast<std::size_t>(
            std::lround(target.normalized_y * static_cast<float>(image.height()) - 0.5F));
        require(target.color == image.pixel(x, y),
                "literal target did not preserve its source pixel RGBA");
        if (target.cyan_region)
        {
            ++cyan;
        }
        if (y < 1'440)
        {
            ++primary_line;
        }
        else
        {
            ++home_platform_line;
        }
    }
    require(cyan == 471'288, "literal cyan-region classification changed");
    require(primary_line == 958'713, "primary blAIne target count changed");
    require(home_platform_line == 22'509, "Home Platform target count changed");
}

void adaptive_density_is_deterministic_and_source_derived()
{
    const SourceImage image = load_source();
    const WordmarkTargets first = WordmarkTargets::derive(image, DensityMode::adaptive);
    const WordmarkTargets second = WordmarkTargets::derive(image, DensityMode::adaptive);
    require(first.sampling_step() == 2, "adaptive sampling step changed");
    require(first.targets().size() == 247'142, "adaptive target count changed");
    require(first.targets().size() == second.targets().size(),
            "adaptive target count is nondeterministic");

    for (std::size_t index = 0; index < first.targets().size(); ++index)
    {
        const ImageTarget& left = first.targets()[index];
        const ImageTarget& right = second.targets()[index];
        require_close(left.normalized_x, right.normalized_x,
                      "adaptive normalized x is nondeterministic");
        require_close(left.normalized_y, right.normalized_y,
                      "adaptive normalized y is nondeterministic");
        require(left.color == right.color, "adaptive source color is nondeterministic");
        require(left.cyan_region == right.cyan_region,
                "adaptive cyan classification is nondeterministic");

        const auto x = static_cast<std::size_t>(
            std::lround(left.normalized_x * static_cast<float>(image.width()) - 0.5F));
        const auto y = static_cast<std::size_t>(
            std::lround(left.normalized_y * static_cast<float>(image.height()) - 0.5F));
        require(left.color == image.pixel(x, y),
                "adaptive target did not retain an actual source-pixel RGBA");
    }
}

void aspect_fit_preserves_source_proportions_at_hd_sizes()
{
    const Placement native = blaine::demo::aspect_fit(3'840, 2'160, 1280.0F, 800.0F);
    const Placement hd = blaine::demo::aspect_fit(3'840, 2'160, 1920.0F, 1080.0F);

    require_close(native.width, 1152.0, "native placement width changed");
    require(native.left >= 0.0F && native.top >= 0.0F,
            "native placement is clipped");
    require(native.left + native.width <= 1280.0F &&
                native.top + native.height <= 800.0F,
            "native placement exceeds drawable bounds");
    require_close(native.width / native.height, 3840.0 / 2160.0,
                  "native placement changed artwork proportions");
    require_close(hd.height, 972.0, "1080p placement height changed");
    require(hd.left + hd.width <= 1920.0F && hd.top + hd.height <= 1080.0F,
            "1080p placement exceeds output bounds");
    require_close(hd.width / hd.height, 3840.0 / 2160.0,
                  "1080p placement changed artwork proportions");
}

void scene_motion_restart_and_scaling_are_deterministic()
{
    const SourceImage image = load_source();
    const WordmarkTargets targets = WordmarkTargets::derive(image, DensityMode::adaptive);
    WordmarkScene first{targets};
    WordmarkScene second{targets};

    require(first.particle_count() == 247'142, "adaptive scene particle count changed");
    require_same_draw_data(first.draw_data(1280.0F, 800.0F),
                           second.draw_data(1280.0F, 800.0F));
    first.update(1.25);
    second.update(1.25);
    require_same_draw_data(first.draw_data(1280.0F, 800.0F),
                           second.draw_data(1280.0F, 800.0F));

    first.restart();
    second.restart();
    require_close(first.elapsed_seconds(), 0.0, "restart did not reset core age");
    require_same_draw_data(first.draw_data(1920.0F, 1080.0F),
                           second.draw_data(1920.0F, 1080.0F));
}

void settlement_progresses_without_pop_and_holds_exactly()
{
    const SourceImage image = load_source();
    const WordmarkTargets targets = WordmarkTargets::derive(image, DensityMode::adaptive);
    WordmarkScene scene{targets};

    require_close(scene.clean_composite_opacity(), 0.0,
                  "clean composite was visible at restart");
    require_close(scene.particle_opacity(), 0.15,
                  "particles did not start at the authored low opacity");

    const float initial_radius = scene.draw_data(1920.0F, 1080.0F).front().radius;
    double prior_intro_opacity = scene.particle_opacity();
    for (int frame = 1; frame <= 39; ++frame)
    {
        scene.update(1.0 / 60.0);
        require(scene.particle_opacity() >= prior_intro_opacity,
                "particle intro opacity did not progress continuously");
        require(scene.particle_opacity() - prior_intro_opacity < 0.04,
                "particle intro opacity changed discontinuously");
        require_close(scene.draw_data(1920.0F, 1080.0F).front().radius,
                      initial_radius,
                      "shared particle radius changed during formation");
        prior_intro_opacity = scene.particle_opacity();
    }

    scene.update(3.15 - scene.elapsed_seconds());
    require_close(scene.clean_composite_opacity(), 0.0,
                  "clean composite started before final convergence");

    double prior_composite = scene.clean_composite_opacity();
    double prior_particle_opacity = scene.particle_opacity();
    for (int frame = 1; frame <= 51; ++frame)
    {
        scene.update(1.0 / 60.0);
        require(scene.clean_composite_opacity() > prior_composite,
                "clean composite opacity did not progress continuously");
        require(scene.particle_opacity() < prior_particle_opacity,
                "particle opacity did not recede continuously");
        require(scene.clean_composite_opacity() - prior_composite < 0.04,
                "clean composite opacity changed discontinuously");
        require(prior_particle_opacity - scene.particle_opacity() < 0.04,
                "particle opacity changed discontinuously");
        require_close(scene.particle_opacity(), 1.0 - scene.clean_composite_opacity(),
                      "settlement layer opacities were not complementary");
        require_close(scene.draw_data(1920.0F, 1080.0F).front().radius,
                      initial_radius,
                      "shared particle radius changed during settlement");
        prior_composite = scene.clean_composite_opacity();
        prior_particle_opacity = scene.particle_opacity();
    }
    scene.update(0.001);

    require(scene.assembled(), "scene did not settle at four seconds");
    require_close(scene.clean_composite_opacity(), 1.0,
                  "clean composite did not reach full opacity at settlement");
    require_close(scene.particle_opacity(), 0.0,
                  "particle layer remained visible at settlement");

    const auto settled = scene.draw_data(1280.0F, 800.0F);
    scene.update(1.0);
    const auto held = scene.draw_data(1280.0F, 800.0F);
    require_same_draw_data(settled, held);

    const Placement placement = blaine::demo::aspect_fit(3'840, 2'160, 1280.0F, 800.0F);
    for (const DrawParticle& particle : settled)
    {
        const double source_x =
            (static_cast<double>(particle.x) - placement.left) /
                placement.source_pixel_scale -
            0.5;
        const double source_y =
            (static_cast<double>(particle.y) - placement.top) /
                placement.source_pixel_scale -
            0.5;
        require_close(source_x, std::round(source_x),
                      "settled x retained positional jitter");
        require_close(source_y, std::round(source_y),
                      "settled y retained positional jitter");
        require(particle.color.alpha == 0,
                "settled particle geometry could still roughen the clean contour");
    }

    scene.restart();
    require_close(scene.clean_composite_opacity(), 0.0,
                  "restart did not hide clean composite");
    require_close(scene.particle_opacity(), 0.15,
                  "restart did not restore authored initial particle opacity");
}

void assembled_draw_data_preserves_colors_and_bounds()
{
    const SourceImage image = load_source();
    const WordmarkTargets targets = WordmarkTargets::derive(image, DensityMode::literal);
    WordmarkScene scene{targets};
    scene.update(4.0);
    require(scene.assembled(), "scene did not assemble at four seconds");

    const Placement placement = blaine::demo::aspect_fit(3'840, 2'160, 1280.0F, 800.0F);
    std::size_t cyan = 0;
    for (const DrawParticle& particle : scene.draw_data(1280.0F, 800.0F))
    {
        require(particle.x >= placement.left && particle.x <= placement.left + placement.width,
                "assembled x is outside aspect-fit placement");
        require(particle.y >= placement.top && particle.y <= placement.top + placement.height,
                "assembled y is outside aspect-fit placement");
        require(particle.color.alpha == 0,
                "settled particle layer did not yield to clean source reconstruction");
        const auto source_x = static_cast<std::size_t>(std::lround(
            (particle.x - placement.left) / placement.source_pixel_scale - 0.5F));
        const auto source_y = static_cast<std::size_t>(std::lround(
            (particle.y - placement.top) / placement.source_pixel_scale - 0.5F));
        const RgbaPixel& source = image.pixel(source_x, source_y);
        require(particle.color.red == source.red &&
                    particle.color.green == source.green &&
                    particle.color.blue == source.blue,
                "settled convergence changed source-derived particle color");
        if (particle.glow)
        {
            ++cyan;
        }
    }
    require(cyan == 471'288, "assembled cyan-region count changed");
}

void alpha_rule_and_invalid_inputs_are_rejected_deterministically()
{
    const RgbaPixel background{16, 20, 25, 255};
    std::vector<RgbaPixel> pixels(9, background);
    pixels[4] = RgbaPixel{200, 220, 240, 15};
    bool empty_rejected = false;
    try
    {
        static_cast<void>(WordmarkTargets::derive(
            SourceImage{3, 3, pixels}, DensityMode::literal));
    }
    catch (const std::invalid_argument&)
    {
        empty_rejected = true;
    }
    require(empty_rejected, "pixel below the alpha rule was treated as meaningful");

    pixels[4].alpha = WordmarkTargets::meaningful_alpha_minimum;
    const WordmarkTargets accepted = WordmarkTargets::derive(
        SourceImage{3, 3, pixels}, DensityMode::literal);
    require(accepted.targets().size() == 1,
            "pixel at the alpha threshold was not retained");

    bool bad_dimensions_rejected = false;
    try
    {
        static_cast<void>(SourceImage{2, 2, std::vector<RgbaPixel>(3)});
    }
    catch (const std::invalid_argument&)
    {
        bad_dimensions_rejected = true;
    }
    require(bad_dimensions_rejected, "invalid image dimensions were accepted");

    bool missing_png_rejected = false;
    try
    {
        static_cast<void>(SourceImage::load_png("/definitely/missing/blAIne.png"));
    }
    catch (const std::runtime_error&)
    {
        missing_png_rejected = true;
    }
    require(missing_png_rejected, "missing PNG was accepted");
}

}

int main()
{
    try
    {
        png_decode_and_source_characteristics_are_exact();
        literal_targets_are_per_meaningful_source_pixel();
        adaptive_density_is_deterministic_and_source_derived();
        aspect_fit_preserves_source_proportions_at_hd_sizes();
        scene_motion_restart_and_scaling_are_deterministic();
        settlement_progresses_without_pop_and_holds_exactly();
        assembled_draw_data_preserves_colors_and_bounds();
        alpha_rule_and_invalid_inputs_are_rejected_deterministically();
    }
    catch (const std::exception& error)
    {
        std::cerr << "wordmark scene test failure: " << error.what() << '\n';
        return EXIT_FAILURE;
    }

    std::cout << "wordmark website-brand scene tests passed\n";
    return EXIT_SUCCESS;
}
