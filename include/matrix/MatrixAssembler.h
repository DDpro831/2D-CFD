#pragma once

#include "common/Grid2D.h"
#include "matrix/SparseMatrix.h"

namespace cfd {

class MatrixAssembler {
public:
    virtual ~MatrixAssembler() = default;
    virtual SparseMatrix buildLaplacian(const Grid2D& grid, float a, float c) const;
};

} // namespace cfd
