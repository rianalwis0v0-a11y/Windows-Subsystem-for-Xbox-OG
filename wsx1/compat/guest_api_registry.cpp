#include "guest_api_registry.hpp"

#include <utility>

namespace wsx::compat {

std::string GuestApiRegistry::key(const std::string& library, Ordinal ordinal) {
    return library + "#" + std::to_string(ordinal);
}

bool GuestApiRegistry::add(Export value) {
    if (value.library.empty() || value.name.empty() || value.ordinal == 0 || !value.handler) {
        return false;
    }
    return exports_.emplace(key(value.library, value.ordinal), std::move(value)).second;
}

const Export* GuestApiRegistry::find(
    const std::string& library,
    Ordinal ordinal
) const {
    const auto it = exports_.find(key(library, ordinal));
    return it == exports_.end() ? nullptr : &it->second;
}

DispatchStatus GuestApiRegistry::dispatch(
    const std::string& library,
    Ordinal ordinal,
    GuestCallFrame& frame
) const {
    if (library.empty() || ordinal == 0 ||
        (frame.argument_count != 0 && frame.arguments == nullptr)) {
        return DispatchStatus::InvalidArgument;
    }

    const Export* entry = find(library, ordinal);
    if (entry == nullptr) {
        return DispatchStatus::UnsupportedExport;
    }

    return entry->handler(frame);
}

} // namespace wsx::compat
