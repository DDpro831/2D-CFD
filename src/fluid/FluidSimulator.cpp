#include "fluid/FluidSimulator.h"

#include <algorithm>

namespace cfd {

FluidSimulator::FluidSimulator(Grid2D grid,
                               Material material,
                               float dt,
                               const BoundaryCondition& boundary,
                               const Interpolator& interpolator,
                               const MatrixAssembler& assembler,
                               const LinearSolver& solver)
    : grid_(grid),
      material_(material),
      dt_(dt),
      field_(grid_),
      boundary_(boundary),
      interpolator_(interpolator),
      assembler_(assembler),
      solver_(solver) {}

void FluidSimulator::addDensity(int x, int y, float amount) {
    field_.density[grid_.index(x, y)] += amount;
}

void FluidSimulator::addVelocity(int x, int y, float amountX, float amountY) {
    int idx = grid_.index(x, y);
    field_.u[idx] += amountX;
    field_.v[idx] += amountY;
}

void FluidSimulator::diffuse(int b, std::vector<float>& x, const std::vector<float>& x0, float coeff) {
    float a = dt_ * coeff * grid_.resolution() * grid_.resolution();
    auto matrix = assembler_.buildLaplacian(grid_, a, 1.0f + 4.0f * a);
    x = x0;
    solver_.solve(b, grid_, matrix, x, x0);
}

void FluidSimulator::advect(int b,
                            std::vector<float>& d,
                            const std::vector<float>& d0,
                            const std::vector<float>& u,
                            const std::vector<float>& v) {
    float dt0 = dt_ * grid_.resolution();

    for (int j = 1; j <= grid_.resolution(); ++j) {
        for (int i = 1; i <= grid_.resolution(); ++i) {
            float x = static_cast<float>(i) - dt0 * u[grid_.index(i, j)];
            float y = static_cast<float>(j) - dt0 * v[grid_.index(i, j)];
            d[grid_.index(i, j)] = interpolator_.sample(grid_, d0, x, y);
        }
    }

    boundary_.apply(b, grid_, d);
}

void FluidSimulator::project(std::vector<float>& u, std::vector<float>& v) {
    int n = grid_.resolution();
    for (int j = 1; j <= n; ++j) {
        for (int i = 1; i <= n; ++i) {
            field_.divergence[grid_.index(i, j)] =
                -0.5f * (u[grid_.index(i + 1, j)] - u[grid_.index(i - 1, j)] +
                         v[grid_.index(i, j + 1)] - v[grid_.index(i, j - 1)]) / n;
            field_.pressure[grid_.index(i, j)] = 0.0f;
        }
    }

    boundary_.apply(0, grid_, field_.divergence);
    boundary_.apply(0, grid_, field_.pressure);

    auto matrix = assembler_.buildLaplacian(grid_, 1.0f, 4.0f);
    solver_.solve(0, grid_, matrix, field_.pressure, field_.divergence);

    for (int j = 1; j <= n; ++j) {
        for (int i = 1; i <= n; ++i) {
            u[grid_.index(i, j)] -= 0.5f * n * (field_.pressure[grid_.index(i + 1, j)] - field_.pressure[grid_.index(i - 1, j)]);
            v[grid_.index(i, j)] -= 0.5f * n * (field_.pressure[grid_.index(i, j + 1)] - field_.pressure[grid_.index(i, j - 1)]);
        }
    }

    boundary_.apply(1, grid_, u);
    boundary_.apply(2, grid_, v);
}

void FluidSimulator::step() {
    std::fill(field_.uPrev.begin(), field_.uPrev.end(), 0.0f);
    std::fill(field_.vPrev.begin(), field_.vPrev.end(), 0.0f);
    std::fill(field_.densityPrev.begin(), field_.densityPrev.end(), 0.0f);

    diffuse(1, field_.uPrev, field_.u, material_.viscosity);
    diffuse(2, field_.vPrev, field_.v, material_.viscosity);
    project(field_.uPrev, field_.vPrev);

    advect(1, field_.u, field_.uPrev, field_.uPrev, field_.vPrev);
    advect(2, field_.v, field_.vPrev, field_.uPrev, field_.vPrev);
    project(field_.u, field_.v);

    diffuse(0, field_.densityPrev, field_.density, material_.diffusion);
    advect(0, field_.density, field_.densityPrev, field_.u, field_.v);
}

} // namespace cfd
