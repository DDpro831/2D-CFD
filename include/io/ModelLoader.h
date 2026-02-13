#pragma once

#include <string>

namespace cfd {

struct SimulationConfig {
    int resolution{128};
    int totalSteps{200};
    float dt{0.1f};
    std::string material{"smoke"};
};

class ModelLoader {
public:
    // 读取简单 key=value 配置文件，未知字段会忽略。
    SimulationConfig loadConfig(const std::string& path) const;
};

} // namespace cfd
