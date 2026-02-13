#include "io/ModelLoader.h"

#include <fstream>
#include <sstream>

namespace cfd {

SimulationConfig ModelLoader::loadConfig(const std::string& path) const {
    SimulationConfig cfg;

    std::ifstream in(path);
    if (!in) {
        return cfg;
    }

    std::string line;
    while (std::getline(in, line)) {
        auto pos = line.find('=');
        if (pos == std::string::npos) {
            continue;
        }

        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);
        std::istringstream iss(value);

        if (key == "resolution") {
            iss >> cfg.resolution;
        } else if (key == "totalSteps") {
            iss >> cfg.totalSteps;
        } else if (key == "dt") {
            iss >> cfg.dt;
        } else if (key == "material") {
            cfg.material = value;
        }
    }

    return cfg;
}

} // namespace cfd
