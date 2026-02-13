#pragma once

#include "boundary/BoundaryCondition.h"
#include "solver/LinearSolver.h"

namespace cfd {

class GaussSeidelSolver final : public LinearSolver {
public:
    explicit GaussSeidelSolver(const BoundaryCondition& boundary, int iterations = 20)
        : boundary_(boundary), iterations_(iterations) {}

    void solve(int b,
               const Grid2D& grid,
               const SparseMatrix& matrix,
               std::vector<float>& x,
               const std::vector<float>& rhs) const override;

private:
    const BoundaryCondition& boundary_;
    int iterations_;
};

} // namespace cfd
