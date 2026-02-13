#pragma once

#include <tuple>
#include <vector>

namespace cfd {

class SparseMatrix {
public:
    using Entry = std::tuple<int, int, float>;

    explicit SparseMatrix(int dimension = 0) : dimension_(dimension) {}

    int dimension() const { return dimension_; }
    void setDimension(int d) { dimension_ = d; entries_.clear(); }

    void addEntry(int row, int col, float value) { entries_.emplace_back(row, col, value); }
    const std::vector<Entry>& entries() const { return entries_; }

private:
    int dimension_;
    std::vector<Entry> entries_;
};

} // namespace cfd
