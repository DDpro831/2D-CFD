#pragma once

#include "common/Grid2D.h"

#include <string>
#include <vector>

namespace cfd {

class FieldWriter {
public:
    void writeDensityAsPPM(const Grid2D& grid,
                           const std::vector<float>& density,
                           const std::string& filename) const;
};

} // namespace cfd
