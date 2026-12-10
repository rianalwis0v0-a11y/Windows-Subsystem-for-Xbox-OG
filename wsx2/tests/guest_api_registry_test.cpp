#include "../compat/guest_api_registry.hpp"

#include <cassert>
#include <cstdint>
#include <vector>

namespace {

wsx::compat::DispatchStatus init_devices(wsx::compat::GuestCallFrame& frame) noexcept {
    if (frame.argument_count != 1 || frame.arguments[0] != 42) {
        return wsx::compat::DispatchStatus::InvalidArgument;
    }
    frame.result = 0x1234;
    frame.guest_status = 0;
    return wsx::compat::DispatchStatus::Success;
}

} // namespace

int main() {
    using namespace wsx::compat;

    GuestApiRegistry registry;
    Export implemented{"XAPI", 1, "TestImplemented", &init_devices};
    implemented.minimum_arguments = 1;
    implemented.maximum_arguments = 1;
    assert(registry.add(implemented));

    Export known_but_unimplemented{"xboxkrnl.exe", 165, "MmAllocateContiguousMemory", nullptr};
    known_but_unimplemented.minimum_arguments = 1;
    known_but_unimplemented.maximum_arguments = 1;
    assert(registry.add(known_but_unimplemented));

    Export data_export{"xboxkrnl.exe", 156, "KeTickCount", nullptr};
    data_export.kind = ExportKind::Data;
    data_export.calling_convention = CallingConvention::Data;
    data_export.minimum_arguments = 0;
    data_export.maximum_arguments = 0;
    data_export.guest_data_address = 0x00740020;
    assert(registry.add(data_export));

    assert(registry.size() == 3);
    assert(registry.find("XAPI", 1) != nullptr);
    assert(registry.find("XAPI", 99) == nullptr);
    assert(!registry.add(implemented));

    const std::uint64_t args[] = {42};
    GuestCallFrame frame{args, 1, 0, 99};
    assert(registry.dispatch("XAPI", 1, frame) == DispatchStatus::Success);
    assert(frame.result == 0x1234);
    assert(frame.guest_status == 0);

    GuestCallFrame no_args{};
    assert(registry.dispatch("XAPI", 1, no_args) == DispatchStatus::InvalidArgument);
    assert(registry.dispatch("xboxkrnl.exe", 165, frame) == DispatchStatus::UnsupportedExport);
    assert(registry.dispatch("xboxkrnl.exe", 156, frame) == DispatchStatus::UnsupportedExport);
    assert(registry.dispatch("XAPI", 99, frame) == DispatchStatus::UnsupportedExport);
    assert(registry.dispatch("", 1, frame) == DispatchStatus::InvalidArgument);

    std::uint32_t data_address = 0;
    assert(registry.resolve_data("xboxkrnl.exe", 156, data_address));
    assert(data_address == 0x00740020);
    assert(!registry.resolve_data("XAPI", 1, data_address));

    GuestCallFrame invalid_frame{nullptr, 1, 0, 0};
    assert(registry.dispatch("XAPI", 1, invalid_frame) == DispatchStatus::InvalidArgument);

    Ordinal decoded = 0;
    assert(decode_kernel_thunk(0, decoded) == ThunkDecodeStatus::Terminator);
    assert(decoded == 0);
    assert(decode_kernel_thunk(0x80000001u, decoded) == ThunkDecodeStatus::Import);
    assert(decoded == 1);
    assert(decode_kernel_thunk(0x800000A5u, decoded) == ThunkDecodeStatus::Import);
    assert(decoded == 165);
    assert(decode_kernel_thunk(0x00000001u, decoded) == ThunkDecodeStatus::Invalid);
    assert(decode_kernel_thunk(0x80000000u, decoded) == ThunkDecodeStatus::Invalid);
    assert(decode_kernel_thunk(0x80010000u, decoded) == ThunkDecodeStatus::Invalid);

    const std::uint32_t thunk_table[] = {0x80000001u, 0x800000A5u, 0u, 0u};
    std::vector<Ordinal> decoded_ordinals{77};
    assert(decode_kernel_thunk_table(thunk_table, 4, decoded_ordinals) == ThunkTableStatus::Success);
    assert(decoded_ordinals.size() == 2);
    assert(decoded_ordinals[0] == 1 && decoded_ordinals[1] == 165);

    const std::uint32_t missing_terminator[] = {0x80000001u, 0x800000A5u};
    assert(decode_kernel_thunk_table(missing_terminator, 2, decoded_ordinals) == ThunkTableStatus::MissingTerminator);
    assert(decoded_ordinals.size() == 2);
    const std::uint32_t malformed_table[] = {0x80000001u, 1u, 0u};
    assert(decode_kernel_thunk_table(malformed_table, 3, decoded_ordinals) == ThunkTableStatus::InvalidEntry);
    assert(decode_kernel_thunk_table(nullptr, 0, decoded_ordinals) == ThunkTableStatus::InvalidArgument);

    Export bad_data{"xboxkrnl.exe", 200, "BadData", nullptr};
    bad_data.kind = ExportKind::Data;
    bad_data.calling_convention = CallingConvention::Data;
    assert(!registry.add(bad_data));

    return 0;
}
