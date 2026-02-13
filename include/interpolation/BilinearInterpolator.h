#pragma once

#include "interpolation/Interpolator.h"

namespace cfd {

class BilinearInterpolator final : public Interpolator {
public:
    float sample(const Grid2D& grid,
                 const std::vector<float>& field,
                 float x,
                 float y) const override;
};

} // namespace cfd
