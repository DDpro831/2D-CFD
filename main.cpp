#include "boundary/SimpleBoundary.h"
#include "fluid/FluidSimulator.h"
#include "interpolation/BilinearInterpolator.h"
#include "io/FieldWriter.h"
#include "io/ModelLoader.h"
#include "material/MaterialLibrary.h"
#include "matrix/MatrixAssembler.h"
#include "matrix/MatrixLister.h"
#include "solver/GaussSeidelSolver.h"

#include <iomanip>
#include <iostream>

int main() {
    cfd::ModelLoader loader;
    cfd::SimulationConfig cfg = loader.loadConfig("model.cfg");

    cfd::MaterialLibrary materialLibrary;
    cfd::Material mat = materialLibrary.find(cfg.material).value_or(cfd::Material{});

    cfd::Grid2D grid(cfg.resolution);
    cfd::SimpleBoundary boundary;
    cfd::BilinearInterpolator interpolator;
    cfd::MatrixAssembler assembler;
    cfd::GaussSeidelSolver solver(boundary, 20);
    cfd::FluidSimulator simulator(grid, mat, cfg.dt, boundary, interpolator, assembler, solver);

    int cx = cfg.resolution / 2;
    int cy = cfg.resolution / 2;

    for (int t = 0; t < cfg.totalSteps; ++t) {
        for (int y = cy - 2; y <= cy + 2; ++y) {
            for (int x = cx - 2; x <= cx + 2; ++x) {
                simulator.addDensity(x, y, 0.04f);
                simulator.addVelocity(x, y, 0.09f, 0.12f);
            }
        }
        simulator.step();
    }

    cfd::FieldWriter writer;
    writer.writeDensityAsPPM(simulator.grid(), simulator.field().density, "density_final.ppm");

    auto lap = assembler.buildLaplacian(simulator.grid(), 1.0f, 4.0f);
    cfd::MatrixLister lister;
    lister.list(lap, std::cout, 10);

    std::cout << "中心密度采样:\n";
    for (int j = cy - 2; j <= cy + 2; ++j) {
        for (int i = cx - 2; i <= cx + 2; ++i) {
            std::cout << std::fixed << std::setprecision(2)
                      << simulator.field().density[simulator.grid().index(i, j)] << ' ';
        }
        std::cout << '\n';
    }

    std::cout << "模拟完成，输出 density_final.ppm\n";
    return 0;
}
