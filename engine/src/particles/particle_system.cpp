#include <blaine/particles/particle_system.hpp>

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace blaine::particles
{
namespace
{

bool is_finite(const Vector3& value) noexcept
{
    return std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z);
}

void validate_config(const EmitterConfig& config)
{
    const Particle& particle = config.initial_particle;

    if (!is_finite(particle.position) || !is_finite(particle.velocity) ||
        !is_finite(particle.acceleration))
    {
        throw std::invalid_argument{"particle state must be finite"};
    }

    if (!std::isfinite(particle.lifetime_seconds) || particle.lifetime_seconds <= 0.0)
    {
        throw std::invalid_argument{"particle lifetime must be finite and positive"};
    }

    if (!std::isfinite(config.particles_per_second) || config.particles_per_second < 0.0)
    {
        throw std::invalid_argument{"particle emission rate must be finite and non-negative"};
    }
}

void integrate(Particle& particle, double timestep_seconds) noexcept
{
    const double half_timestep_squared = 0.5 * timestep_seconds * timestep_seconds;

    particle.position.x += particle.velocity.x * timestep_seconds +
                           particle.acceleration.x * half_timestep_squared;
    particle.position.y += particle.velocity.y * timestep_seconds +
                           particle.acceleration.y * half_timestep_squared;
    particle.position.z += particle.velocity.z * timestep_seconds +
                           particle.acceleration.z * half_timestep_squared;

    particle.velocity.x += particle.acceleration.x * timestep_seconds;
    particle.velocity.y += particle.acceleration.y * timestep_seconds;
    particle.velocity.z += particle.acceleration.z * timestep_seconds;
    particle.age_seconds += timestep_seconds;
}

}

bool Particle::is_alive() const noexcept
{
    return age_seconds < lifetime_seconds;
}

ParticleSystem::ParticleSystem(EmitterConfig config)
    : config_{config}
{
    validate_config(config_);
    particles_.reserve(config_.max_particles);
}

bool ParticleSystem::spawn()
{
    if (particles_.size() >= config_.max_particles)
    {
        return false;
    }

    Particle particle = config_.initial_particle;
    particle.age_seconds = 0.0;
    particles_.push_back(particle);
    return true;
}

void ParticleSystem::update(double timestep_seconds)
{
    if (!std::isfinite(timestep_seconds) || timestep_seconds < 0.0)
    {
        throw std::invalid_argument{"particle timestep must be finite and non-negative"};
    }

    for (Particle& particle : particles_)
    {
        integrate(particle, timestep_seconds);
    }

    std::erase_if(particles_, [](const Particle& particle) {
        return !particle.is_alive();
    });

    emission_accumulator_ += config_.particles_per_second * timestep_seconds;
    if (!std::isfinite(emission_accumulator_))
    {
        throw std::overflow_error{"particle emission accumulator overflowed"};
    }

    const double whole_particles = std::floor(emission_accumulator_);
    emission_accumulator_ -= whole_particles;

    const double size_limit = static_cast<double>(std::numeric_limits<std::size_t>::max());
    const std::size_t requested = whole_particles >= size_limit
                                      ? std::numeric_limits<std::size_t>::max()
                                      : static_cast<std::size_t>(whole_particles);
    const std::size_t available = config_.max_particles - particles_.size();
    const std::size_t spawn_count = std::min(requested, available);

    for (std::size_t index = 0; index < spawn_count; ++index)
    {
        static_cast<void>(spawn());
    }
}

void ParticleSystem::clear() noexcept
{
    particles_.clear();
    emission_accumulator_ = 0.0;
}

std::span<const Particle> ParticleSystem::particles() const noexcept
{
    return particles_;
}

std::size_t ParticleSystem::particle_count() const noexcept
{
    return particles_.size();
}

}
