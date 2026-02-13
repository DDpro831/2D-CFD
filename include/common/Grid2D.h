#pragma once

#include <algorithm>

namespace cfd {

class Grid2D {
public:
    explicit Grid2D(int resolution = 128) : n_(resolution) {}

    int resolution() const { return n_; }
    int sizeWithBoundary() const { return (n_ + 2) * (n_ + 2); }

    int clampX(int x) const { return std::clamp(x, 0, n_ + 1); }
    int clampY(int y) const { return std::clamp(y, 0, n_ + 1); }

    int index(int x, int y) const {
        x = clampX(x);
        y = clampY(y);
        return x + (n_ + 2) * y;
    }

private:
    int n_;
};

} // namespace cfd
