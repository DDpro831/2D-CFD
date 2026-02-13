#pragma once

#include "boundary/BoundaryCondition.h"
#include "common/Grid2D.h"
#include "fluid/FluidField.h"
#include "interpolation/Interpolator.h"
#include "material/Material.h"
#include "matrix/MatrixAssembler.h"
#include "solver/LinearSolver.h"

namespace cfd {

class FluidSimulator {
public:
    FluidSimulator(Grid2D grid,
                   Material material,
                   float dt,
                   const BoundaryCondition& boundary,
                   const Interpolator& interpolator,
                   const MatrixAssembler& assembler,
                   const LinearSolver& solver);

    void addDensity(int x, int y, float amount);
    void addVelocity(int x, int y, float amountX, float amountY);
    void step();

    const Grid2D& grid() const { return grid_; }
    const FluidField& field() const { return field_; }

private:
    void diffuse(int b, std::vector<float>& x, const std::vector<float>& x0, float coeff);
    void advect(int b,
                std::vector<float>& d,
                const std::vector<float>& d0,
                const std::vector<float>& u,
                const std::vector<float>& v);
    void project(std::vector<float>& u, std::vector<float>& v);

    Grid2D grid_;
    Material material_;
    float dt_;
    FluidField field_;

    const BoundaryCondition& boundary_;
    const Interpolator& interpolator_;
    const MatrixAssembler& assembler_;
    const LinearSolver& solver_;
};

} // namespace cfd
