#include "material/MaterialLibrary.h"

namespace cfd {

MaterialLibrary::MaterialLibrary() {
    registerMaterial(Material{"air", 1.225f, 0.0000181f, 0.0001f});
    registerMaterial(Material{"water", 998.0f, 0.001f, 0.00001f});
    registerMaterial(Material{"smoke", 1.0f, 0.00001f, 0.0002f});
}

void MaterialLibrary::registerMaterial(const Material& material) {
    materials_[material.name] = material;
}

std::optional<Material> MaterialLibrary::find(const std::string& name) const {
    auto it = materials_.find(name);
    if (it == materials_.end()) {
        return std::nullopt;
    }
    return it->second;
}

} // namespace cfd
