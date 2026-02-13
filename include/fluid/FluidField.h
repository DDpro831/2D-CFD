#pragma once

#include "common/Grid2D.h"

#include <vector>

namespace cfd {

struct FluidField {
    explicit FluidField(const Grid2D& grid)
        : u(grid.sizeWithBoundary(), 0.0f),
          v(grid.sizeWithBoundary(), 0.0f),
          uPrev(grid.sizeWithBoundary(), 0.0f),
          vPrev(grid.sizeWithBoundary(), 0.0f),
          density(grid.sizeWithBoundary(), 0.0f),
          densityPrev(grid.sizeWithBoundary(), 0.0f),
          pressure(grid.sizeWithBoundary(), 0.0f),
          divergence(grid.sizeWithBoundary(), 0.0f) {}

    std::vector<float> u;
    std::vector<float> v;
    std::vector<float> uPrev;
    std::vector<float> vPrev;
    std::vector<float> density;
    std::vector<float> densityPrev;
    std::vector<float> pressure;
    std::vector<float> divergence;
};

} // namespace cfd
