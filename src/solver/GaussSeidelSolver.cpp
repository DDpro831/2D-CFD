#include "solver/GaussSeidelSolver.h"

namespace cfd {

void GaussSeidelSolver::solve(int b,
                              const Grid2D& grid,
                              const SparseMatrix& matrix,
                              std::vector<float>& x,
                              const std::vector<float>& rhs) const {
    float c = 1.0f;
    float a = 0.0f;

    for (const auto& [r, col, value] : matrix.entries()) {
        if (r == col) {
            c = value;
            break;
        }
    }
    for (const auto& [r, col, value] : matrix.entries()) {
        if (r != col) {
            a = -value;
            break;
        }
    }

    int n = grid.resolution();
    for (int k = 0; k < iterations_; ++k) {
        for (int j = 1; j <= n; ++j) {
            for (int i = 1; i <= n; ++i) {
                x[grid.index(i, j)] = (rhs[grid.index(i, j)] +
                                       a * (x[grid.index(i - 1, j)] + x[grid.index(i + 1, j)] +
                                            x[grid.index(i, j - 1)] + x[grid.index(i, j + 1)])) /
                                      c;
            }
        }
        boundary_.apply(b, grid, x);
    }
}

} // namespace cfd
