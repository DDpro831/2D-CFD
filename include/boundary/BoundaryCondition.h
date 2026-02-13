#pragma once

#include "common/Grid2D.h"

#include <vector>

namespace cfd {

class BoundaryCondition {
public:
    virtual ~BoundaryCondition() = default;
    virtual void apply(int componentType, const Grid2D& grid, std::vector<float>& field) const = 0;
};

} // namespace cfd
