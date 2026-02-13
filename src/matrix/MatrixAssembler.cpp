#include "matrix/MatrixAssembler.h"

namespace cfd {

SparseMatrix MatrixAssembler::buildLaplacian(const Grid2D& grid, float a, float c) const {
    int n = grid.resolution();
    SparseMatrix matrix((n + 2) * (n + 2));

    for (int j = 1; j <= n; ++j) {
        for (int i = 1; i <= n; ++i) {
            int row = grid.index(i, j);
            matrix.addEntry(row, row, c);
            matrix.addEntry(row, grid.index(i - 1, j), -a);
            matrix.addEntry(row, grid.index(i + 1, j), -a);
            matrix.addEntry(row, grid.index(i, j - 1), -a);
            matrix.addEntry(row, grid.index(i, j + 1), -a);
        }
    }

    return matrix;
}

} // namespace cfd
