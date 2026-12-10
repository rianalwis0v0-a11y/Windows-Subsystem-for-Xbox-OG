#include "guest_api_registry.hpp"

#include <utility>
#include <vector>

namespace wsx::compat {

std::string GuestApiRegistry::key(const std::string& library, Ordinal ordinal) {
    return library + "#" + std::to_string(ordinal);
}

bool GuestApiRegistry::add(Export value) {
    if (value.library.empty() || value.name.empty() || value.ordinal == 0) {
        return false;
    }

    if (value.kind == ExportKind::Function) {
        if (value.calling_convention == CallingConvention::Data ||
            value.minimum_arguments > value.maximum_arguments ||
            value.guest_data_address != 0) {
            return false;
        }
    } else {
        if (value.handler != nullptr ||
            value.calling_convention != CallingConvention::Data ||
            value.guest_data_address == 0 ||
            value.minimum_arguments != 0 ||
            value.maximum_arguments != 0) {
            return false;
        }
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
    if (entry == nullptr || entry->kind != ExportKind::Function) {
        return DispatchStatus::UnsupportedExport;
    }

    if (frame.argument_count < entry->minimum_arguments ||
        frame.argument_count > entry->maximum_arguments) {
        return DispatchStatus::InvalidArgument;
    }

    if (entry->handler == nullptr) {
        return DispatchStatus::UnsupportedExport;
    }

    return entry->handler(frame);
}

bool GuestApiRegistry::resolve_data(
    const std::string& library,
    Ordinal ordinal,
    std::uint32_t& guest_address
) const {
    const Export* entry = find(library, ordinal);
    if (entry == nullptr || entry->kind != ExportKind::Data) {
        return false;
    }
    guest_address = entry->guest_data_address;
    return true;
}

ThunkDecodeStatus decode_kernel_thunk(std::uint32_t raw, Ordinal& ordinal) noexcept {
    ordinal = 0;
    if (raw == 0) {
        return ThunkDecodeStatus::Terminator;
    }
    if ((raw & 0x80000000u) == 0) {
        return ThunkDecodeStatus::Invalid;
    }

    const std::uint32_t decoded = raw & 0x7FFFFFFFu;
    if (decoded == 0 || decoded > 0xFFFFu) {
        return ThunkDecodeStatus::Invalid;
    }

    ordinal = static_cast<Ordinal>(decoded);
    return ThunkDecodeStatus::Import;
}

ThunkTableStatus decode_kernel_thunk_table(
    const std::uint32_t* entries,
    std::size_t entry_count,
    std::vector<Ordinal>& ordinals
) {
    if (entries == nullptr || entry_count == 0) {
        return ThunkTableStatus::InvalidArgument;
    }

    std::vector<Ordinal> decoded;
    for (std::size_t i = 0; i < entry_count; ++i) {
        Ordinal ordinal = 0;
        const auto status = decode_kernel_thunk(entries[i], ordinal);
        if (status == ThunkDecodeStatus::Terminator) {
            ordinals = std::move(decoded);
            return ThunkTableStatus::Success;
        }
        if (status != ThunkDecodeStatus::Import) {
            return ThunkTableStatus::InvalidEntry;
        }
        decoded.push_back(ordinal);
    }
    return ThunkTableStatus::MissingTerminator;
}

} // namespace wsx::compat
