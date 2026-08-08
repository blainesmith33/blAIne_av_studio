#include <blaine/particles/particle_system.hpp>

#include <cmath>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>

namespace
{

using blaine::particles::EmitterConfig;
using blaine::particles::Particle;
using blaine::particles::ParticleSystem;
using blaine::particles::Vector3;

constexpr double tolerance = 1.0e-12;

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

void require_equal(const Particle& actual, const Particle& expected)
{
    require_close(actual.position.x, expected.position.x, "position.x differs");
    require_close(actual.position.y, expected.position.y, "position.y differs");
    require_close(actual.position.z, expected.position.z, "position.z differs");
    require_close(actual.velocity.x, expected.velocity.x, "velocity.x differs");
    require_close(actual.velocity.y, expected.velocity.y, "velocity.y differs");
    require_close(actual.velocity.z, expected.velocity.z, "velocity.z differs");
    require_close(actual.acceleration.x, expected.acceleration.x, "acceleration.x differs");
    require_close(actual.acceleration.y, expected.acceleration.y, "acceleration.y differs");
    require_close(actual.acceleration.z, expected.acceleration.z, "acceleration.z differs");
    require_close(actual.age_seconds, expected.age_seconds, "age differs");
    require_close(actual.lifetime_seconds, expected.lifetime_seconds, "lifetime differs");
}

EmitterConfig test_config()
{
    return EmitterConfig{
        .initial_particle = Particle{
            .position = Vector3{1.0, 2.0, 3.0},
            .velocity = Vector3{4.0, 5.0, 6.0},
            .acceleration = Vector3{0.0, 2.0, -4.0},
            .age_seconds = 9.0,
            .lifetime_seconds = 2.0,
        },
        .particles_per_second = 0.0,
        .max_particles = 8,
    };
}

void spawn_has_deterministic_initial_state()
{
    const EmitterConfig config = test_config();
    ParticleSystem system{config};

    require(system.spawn(), "first particle should spawn");
    require(system.particle_count() == 1, "spawn should add exactly one particle");

    Particle expected = config.initial_particle;
    expected.age_seconds = 0.0;
    require_equal(system.particles().front(), expected);
}

void fixed_timestep_integrates_position_velocity_and_age()
{
    ParticleSystem system{test_config()};
    static_cast<void>(system.spawn());
    system.update(0.5);

    const Particle& particle = system.particles().front();
    require_close(particle.position.x, 3.0, "x position integration failed");
    require_close(particle.position.y, 4.75, "y position integration failed");
    require_close(particle.position.z, 5.5, "z position integration failed");
    require_close(particle.velocity.x, 4.0, "x velocity integration failed");
    require_close(particle.velocity.y, 6.0, "y velocity integration failed");
    require_close(particle.velocity.z, 4.0, "z velocity integration failed");
    require_close(particle.age_seconds, 0.5, "particle age update failed");
}

void lifetime_expiry_is_deterministic()
{
    EmitterConfig config = test_config();
    config.initial_particle.lifetime_seconds = 1.0;
    ParticleSystem system{config};
    static_cast<void>(system.spawn());

    system.update(0.5);
    require(system.particle_count() == 1, "particle expired before its lifetime");

    system.update(0.5);
    require(system.particle_count() == 0, "particle did not expire at its lifetime");
}

void emitter_produces_reproducible_state()
{
    EmitterConfig config = test_config();
    config.particles_per_second = 4.0;
    ParticleSystem first{config};
    ParticleSystem second{config};

    first.update(0.25);
    first.update(0.5);
    second.update(0.25);
    second.update(0.5);

    require(first.particle_count() == 3, "emitter produced an unexpected particle count");
    require(second.particle_count() == first.particle_count(),
            "identical emitters produced different particle counts");

    const std::span<const Particle> first_particles = first.particles();
    const std::span<const Particle> second_particles = second.particles();
    for (std::size_t index = 0; index < first_particles.size(); ++index)
    {
        require_equal(first_particles[index], second_particles[index]);
    }
}

void capacity_is_enforced()
{
    EmitterConfig config = test_config();
    config.max_particles = 2;
    config.particles_per_second = 10.0;
    ParticleSystem system{config};

    system.update(1.0);
    require(system.particle_count() == 2, "emitter exceeded its particle capacity");
    require(!system.spawn(), "manual spawn should fail at particle capacity");
}

void invalid_timestep_is_rejected()
{
    ParticleSystem system{test_config()};
    bool rejected = false;

    try
    {
        system.update(-0.01);
    }
    catch (const std::invalid_argument&)
    {
        rejected = true;
    }

    require(rejected, "negative timestep should be rejected");
}

}

int main()
{
    try
    {
        spawn_has_deterministic_initial_state();
        fixed_timestep_integrates_position_velocity_and_age();
        lifetime_expiry_is_deterministic();
        emitter_produces_reproducible_state();
        capacity_is_enforced();
        invalid_timestep_is_rejected();
    }
    catch (const std::exception& error)
    {
        std::cerr << "particle core test failure: " << error.what() << '\n';
        return EXIT_FAILURE;
    }

    std::cout << "particle core tests passed\n";
    return EXIT_SUCCESS;
}
