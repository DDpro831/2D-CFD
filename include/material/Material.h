#pragma once

#include <string>

namespace cfd {

struct Material {
    std::string name{"default"};
    float density{1.0f};
    float viscosity{0.00001f};
    float diffusion{0.0001f};
};

} // namespace cfd
