#pragma once

#include "common/Grid2D.h"
#include "matrix/SparseMatrix.h"

#include <vector>

namespace cfd {

class LinearSolver {
public:
    virtual ~LinearSolver() = default;
    virtual void solve(int b,
                       const Grid2D& grid,
                       const SparseMatrix& matrix,
                       std::vector<float>& x,
                       const std::vector<float>& rhs) const = 0;
};

} // namespace cfd
