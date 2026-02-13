#include "io/FieldWriter.h"

#include <algorithm>
#include <fstream>

namespace cfd {

void FieldWriter::writeDensityAsPPM(const Grid2D& grid,
                                    const std::vector<float>& density,
                                    const std::string& filename) const {
    std::ofstream out(filename);
    int n = grid.resolution();
    out << "P3\n" << n << ' ' << n << "\n255\n";

    for (int j = 1; j <= n; ++j) {
        for (int i = 1; i <= n; ++i) {
            float d = std::clamp(density[grid.index(i, j)], 0.0f, 1.0f);
            int c = static_cast<int>(d * 255.0f);
            out << c << ' ' << c << ' ' << c << ' ';
        }
        out << '\n';
    }
}

} // namespace cfd
