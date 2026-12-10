#include "guest_api_registry.hpp"

#include <utility>

namespace wsx::compat {

std::string GuestApiRegistry::key(const std::string& library, Ordinal ordinal) {
    return library + "#" + std::to_string(ordinal);
}

bool GuestApiRegistry::add(Export value) {
    if (value.library.empty() || value.name.empty() || !value.ordinal || !value.handler) {
        return false;
    }
    return exports_.emplace(key(value.library, value.ordinal), std::move(value)).second;
}

const Export* GuestApiRegistry::find(
    const std::string& library,
    Ordinal ordinal
) const noexcept {
    const auto it = exports_.find(key(library, ordinal));
    return it == exports_.end() ? nullptr : &it->second;
}

} // namespace wsx::compat
