#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace wsx::compat {

using Ordinal = std::uint16_t;

enum class DispatchStatus : std::uint8_t {
    Success,
    InvalidArgument,
    UnsupportedExport,
    HandlerFailure
};

enum class ExportKind : std::uint8_t {
    Function,
    Data
};

enum class CallingConvention : std::uint8_t {
    X86Stdcall,
    X86Cdecl,
    Data
};

enum class ThunkDecodeStatus : std::uint8_t {
    Import,
    Terminator,
    Invalid
};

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
    ExportKind kind{ExportKind::Function};
    CallingConvention calling_convention{CallingConvention::X86Stdcall};
    std::uint16_t minimum_arguments{};
    std::uint16_t maximum_arguments{0xFFFF};
    std::uint32_t guest_data_address{};
};

class GuestApiRegistry {
public:
    bool add(Export value);
    const Export* find(const std::string& library, Ordinal ordinal) const;
    DispatchStatus dispatch(
        const std::string& library,
        Ordinal ordinal,
        GuestCallFrame& frame
    ) const;
    bool resolve_data(
        const std::string& library,
        Ordinal ordinal,
        std::uint32_t& guest_address
    ) const;
    std::size_t size() const noexcept { return exports_.size(); }

private:
    static std::string key(const std::string& library, Ordinal ordinal);
    std::unordered_map<std::string, Export> exports_;
};

// Xbox kernel import thunks use bit 31 to mark an ordinal import.
// A zero entry terminates the thunk array. This decoder does not assume that
// every possible kernel ordinal has been implemented by WSX.
ThunkDecodeStatus decode_kernel_thunk(std::uint32_t raw, Ordinal& ordinal) noexcept;

enum class ThunkTableStatus : std::uint8_t {
    Success, InvalidArgument, InvalidEntry, MissingTerminator
};

// Parses a bounded XBE kernel-thunk array and requires its zero terminator.
ThunkTableStatus decode_kernel_thunk_table(
    const std::uint32_t* entries, std::size_t entry_count,
    std::vector<Ordinal>& ordinals
);

} // namespace wsx::compat
