#pragma once

#include <cstddef>
#include <span>
#include <vector>

namespace blaine::particles
{

struct Vector3
{
    double x{};
    double y{};
    double z{};
};

struct Particle
{
    Vector3 position{};
    Vector3 velocity{};
    Vector3 acceleration{};
    double age_seconds{};
    double lifetime_seconds{1.0};

    [[nodiscard]] bool is_alive() const noexcept;
};

struct EmitterConfig
{
    Particle initial_particle{};
    double particles_per_second{};
    std::size_t max_particles{1024};
};

class ParticleSystem
{
public:
    explicit ParticleSystem(EmitterConfig config = {});

    [[nodiscard]] bool spawn();
    void update(double timestep_seconds);
    void clear() noexcept;

    [[nodiscard]] std::span<const Particle> particles() const noexcept;
    [[nodiscard]] std::size_t particle_count() const noexcept;

private:
    EmitterConfig config_;
    std::vector<Particle> particles_;
    double emission_accumulator_{};
};

}
