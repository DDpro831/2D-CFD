#include "matrix/MatrixLister.h"

namespace cfd {

void MatrixLister::list(const SparseMatrix& matrix, std::ostream& os, int maxEntries) const {
    os << "SparseMatrix dim=" << matrix.dimension() << " entries=" << matrix.entries().size() << '\n';
    int count = 0;
    for (const auto& [r, c, v] : matrix.entries()) {
        os << "(" << r << ", " << c << ") = " << v << '\n';
        if (++count >= maxEntries) {
            break;
        }
    }
}

} // namespace cfd
