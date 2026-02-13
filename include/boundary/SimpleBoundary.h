#pragma once

#include "boundary/BoundaryCondition.h"

namespace cfd {

class SimpleBoundary final : public BoundaryCondition {
public:
    void apply(int componentType, const Grid2D& grid, std::vector<float>& field) const override;
};

} // namespace cfd
