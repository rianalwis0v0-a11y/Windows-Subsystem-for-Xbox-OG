#include "../compat/guest_api_registry.hpp"

#include <cassert>
#include <cstdint>

namespace {

wsx::compat::DispatchStatus init_devices(wsx::compat::GuestCallFrame& frame) noexcept {
    if (frame.argument_count != 1 || frame.arguments[0] != 42) {
        return wsx::compat::DispatchStatus::InvalidArgument;
    }
    frame.result = 0x1234;
    frame.guest_status = 0;
    return wsx::compat::DispatchStatus::Success;
}

wsx::compat::DispatchStatus deliberately_unsupported(
    wsx::compat::GuestCallFrame&
) noexcept {
    return wsx::compat::DispatchStatus::UnsupportedExport;
}

} // namespace

int main() {
    using namespace wsx::compat;

    GuestApiRegistry registry;
    assert(registry.add({"XAPI", 1, "XInitDevices", &init_devices}));
    assert(registry.add({"XAPI", 2, "XUnsupportedExample", &deliberately_unsupported}));
    assert(registry.size() == 2);
    assert(registry.find("XAPI", 1) != nullptr);
    assert(registry.find("XAPI", 99) == nullptr);
    assert(!registry.add({"XAPI", 1, "Duplicate", &init_devices}));
    assert(!registry.add({"XAPI", 3, "MissingHandler", nullptr}));
    assert(!registry.add({"", 4, "MissingLibrary", &init_devices}));
    assert(!registry.add({"XAPI", 0, "InvalidOrdinal", &init_devices}));

    const std::uint64_t args[] = {42};
    GuestCallFrame frame{args, 1, 0, 99};
    assert(registry.dispatch("XAPI", 1, frame) == DispatchStatus::Success);
    assert(frame.result == 0x1234);
    assert(frame.guest_status == 0);

    assert(registry.dispatch("XAPI", 2, frame) == DispatchStatus::UnsupportedExport);
    assert(registry.dispatch("XAPI", 99, frame) == DispatchStatus::UnsupportedExport);
    assert(registry.dispatch("", 1, frame) == DispatchStatus::InvalidArgument);

    GuestCallFrame invalid_frame{nullptr, 1, 0, 0};
    assert(registry.dispatch("XAPI", 1, invalid_frame) == DispatchStatus::InvalidArgument);

    return 0;
}
