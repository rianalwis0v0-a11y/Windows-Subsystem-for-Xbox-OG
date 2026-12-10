#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>

namespace wsx::compat {

using Ordinal = std::uint16_t;

enum class DispatchStatus : std::uint8_t {
    Success,
    InvalidArgument,
    UnsupportedExport,
    HandlerFailure
};

// Arguments are already decoded from the guest ABI by the caller.
// This frame deliberately contains no host pointers supplied by the guest.
struct GuestCallFrame {
    const std::uint64_t* arguments{};
    std::size_t argument_count{};
    std::uint64_t result{};
    std::uint32_t guest_status{};
};

using HostHandler = DispatchStatus (*)(GuestCallFrame&) noexcept;

struct Export {
    std::string library;
    Ordinal ordinal{};
    std::string name;
    HostHandler handler{};
};

// WSX-owned export metadata and dispatch. This is not an XBE loader,
// instruction translator, or implementation of exports not registered here.
class GuestApiRegistry {
public:
    bool add(Export value);
    const Export* find(const std::string& library, Ordinal ordinal) const;
    DispatchStatus dispatch(
        const std::string& library,
        Ordinal ordinal,
        GuestCallFrame& frame
    ) const;
    std::size_t size() const noexcept { return exports_.size(); }

private:
    static std::string key(const std::string& library, Ordinal ordinal);
    std::unordered_map<std::string, Export> exports_;
};

} // namespace wsx::compat
