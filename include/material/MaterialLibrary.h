#pragma once

#include "material/Material.h"

#include <optional>
#include <string>
#include <unordered_map>

namespace cfd {

class MaterialLibrary {
public:
    MaterialLibrary();

    void registerMaterial(const Material& material);
    std::optional<Material> find(const std::string& name) const;

private:
    std::unordered_map<std::string, Material> materials_;
};

} // namespace cfd
