#include "interpolation/BilinearInterpolator.h"

#include <algorithm>
#include <cmath>

namespace cfd {

float BilinearInterpolator::sample(const Grid2D& grid,
                                   const std::vector<float>& field,
                                   float x,
                                   float y) const {
    int n = grid.resolution();
    x = std::clamp(x, 0.5f, static_cast<float>(n) + 0.5f);
    y = std::clamp(y, 0.5f, static_cast<float>(n) + 0.5f);

    int i0 = static_cast<int>(std::floor(x));
    int i1 = i0 + 1;
    int j0 = static_cast<int>(std::floor(y));
    int j1 = j0 + 1;

    float s1 = x - static_cast<float>(i0);
    float s0 = 1.0f - s1;
    float t1 = y - static_cast<float>(j0);
    float t0 = 1.0f - t1;

    return s0 * (t0 * field[grid.index(i0, j0)] + t1 * field[grid.index(i0, j1)]) +
           s1 * (t0 * field[grid.index(i1, j0)] + t1 * field[grid.index(i1, j1)]);
}

} // namespace cfd
