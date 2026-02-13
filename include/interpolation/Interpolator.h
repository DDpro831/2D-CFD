#pragma once

#include "common/Grid2D.h"

#include <vector>

namespace cfd {

class Interpolator {
public:
    virtual ~Interpolator() = default;
    virtual float sample(const Grid2D& grid,
                         const std::vector<float>& field,
                         float x,
                         float y) const = 0;
};

} // namespace cfd
