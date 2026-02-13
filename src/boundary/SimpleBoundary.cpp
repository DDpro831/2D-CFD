#include "boundary/SimpleBoundary.h"

namespace cfd {

void SimpleBoundary::apply(int b, const Grid2D& grid, std::vector<float>& x) const {
    int n = grid.resolution();
    for (int i = 1; i <= n; ++i) {
        x[grid.index(0, i)] = (b == 1) ? -x[grid.index(1, i)] : x[grid.index(1, i)];
        x[grid.index(n + 1, i)] = (b == 1) ? -x[grid.index(n, i)] : x[grid.index(n, i)];
        x[grid.index(i, 0)] = (b == 2) ? -x[grid.index(i, 1)] : x[grid.index(i, 1)];
        x[grid.index(i, n + 1)] = (b == 2) ? -x[grid.index(i, n)] : x[grid.index(i, n)];
    }

    x[grid.index(0, 0)] = 0.5f * (x[grid.index(1, 0)] + x[grid.index(0, 1)]);
    x[grid.index(0, n + 1)] = 0.5f * (x[grid.index(1, n + 1)] + x[grid.index(0, n)]);
    x[grid.index(n + 1, 0)] = 0.5f * (x[grid.index(n, 0)] + x[grid.index(n + 1, 1)]);
    x[grid.index(n + 1, n + 1)] = 0.5f * (x[grid.index(n, n + 1)] + x[grid.index(n + 1, n)]);
}

} // namespace cfd
