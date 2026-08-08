#include <blaine/demo/wordmark_scene.hpp>

#include <cmath>
#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace
{

using blaine::demo::DrawParticle;
using blaine::demo::WordmarkColor;
using blaine::demo::WordmarkMask;
using blaine::demo::WordmarkScene;

constexpr double tolerance = 1.0e-6;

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

WordmarkMask load_mask()
{
    std::ifstream input{BLAINE_WORDMARK_MASK_PATH};
    require(static_cast<bool>(input), "checked-in wordmark mask could not be opened");
    return WordmarkMask::parse(input);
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
        require(first[index].color.red == second[index].color.red, "draw red differs");
        require(first[index].color.green == second[index].color.green, "draw green differs");
        require(first[index].color.blue == second[index].color.blue, "draw blue differs");
        require(first[index].color.alpha == second[index].color.alpha, "draw alpha differs");
        require(first[index].glow == second[index].glow, "draw glow differs");
    }
}

void mask_representation_and_colors_are_stable()
{
    const WordmarkMask mask = load_mask();
    require(mask.wordmark() == "blAIne", "wordmark capitalization changed");
    require(mask.width() == 35, "wordmark mask width changed");
    require(mask.height() == 7, "wordmark mask height changed");
    require(mask.cells().size() == 86, "wordmark target-cell count changed");

    std::size_t pale = 0;
    std::size_t cyan = 0;
    for (const auto& cell : mask.cells())
    {
        if (cell.color == WordmarkColor::cyan)
        {
            ++cyan;
        }
        else
        {
            ++pale;
        }
    }

    require(pale == 53, "pale wordmark-cell count changed");
    require(cyan == 33, "cyan AI-cell count changed");
}

void target_assignment_and_motion_are_deterministic()
{
    const WordmarkMask mask = load_mask();
    WordmarkScene first{mask, 960.0F, 540.0F};
    WordmarkScene second{mask, 960.0F, 540.0F};

    require(first.particle_count() == 774, "expanded particle target count changed");
    require_same_draw_data(first.draw_data(), second.draw_data());

    first.update(1.25);
    second.update(1.25);
    require_same_draw_data(first.draw_data(), second.draw_data());
}

void restart_replays_the_same_initial_state()
{
    const WordmarkMask mask = load_mask();
    WordmarkScene scene{mask, 960.0F, 540.0F};
    const std::vector<DrawParticle> initial = scene.draw_data();

    scene.update(2.0);
    scene.restart();
    require_close(scene.elapsed_seconds(), 0.0, "restart did not reset core age");
    require_same_draw_data(initial, scene.draw_data());
}

void assembled_draw_data_has_expected_classification()
{
    const WordmarkMask mask = load_mask();
    WordmarkScene scene{mask, 960.0F, 540.0F};
    scene.update(4.0);
    require(scene.assembled(), "scene did not assemble at four seconds");

    std::size_t glowing_cyan = 0;
    std::size_t pale = 0;
    for (const DrawParticle& particle : scene.draw_data())
    {
        require(particle.x >= 0.0F && particle.x <= 960.0F, "assembled x is off-screen");
        require(particle.y >= 0.0F && particle.y <= 540.0F, "assembled y is off-screen");
        if (particle.glow)
        {
            require(particle.color.blue > particle.color.red, "AI particle is not blue");
            ++glowing_cyan;
        }
        else
        {
            require(particle.color.red == 220, "surrounding particle is not pale");
            ++pale;
        }
    }

    require(glowing_cyan == 297, "expanded cyan AI target count changed");
    require(pale == 477, "expanded pale target count changed");
}

void invalid_mask_is_rejected()
{
    std::istringstream input{"; wordmark=blAIne\n#?\n"};
    bool rejected = false;
    try
    {
        static_cast<void>(WordmarkMask::parse(input));
    }
    catch (const std::invalid_argument&)
    {
        rejected = true;
    }
    require(rejected, "unsupported mask character was accepted");
}

}

int main()
{
    try
    {
        mask_representation_and_colors_are_stable();
        target_assignment_and_motion_are_deterministic();
        restart_replays_the_same_initial_state();
        assembled_draw_data_has_expected_classification();
        invalid_mask_is_rejected();
    }
    catch (const std::exception& error)
    {
        std::cerr << "wordmark scene test failure: " << error.what() << '\n';
        return EXIT_FAILURE;
    }

    std::cout << "wordmark scene tests passed\n";
    return EXIT_SUCCESS;
}
