#pragma once

#include "matrix/SparseMatrix.h"

#include <ostream>

namespace cfd {

class MatrixLister {
public:
    void list(const SparseMatrix& matrix, std::ostream& os, int maxEntries = 20) const;
};

} // namespace cfd
