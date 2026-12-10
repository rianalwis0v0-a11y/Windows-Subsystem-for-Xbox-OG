#include "../compat/guest_api_registry.hpp"

#include <cassert>

namespace {
void handler() {}
}

int main() {
    wsx::compat::GuestApiRegistry registry;

    assert(registry.add({"XAPI", 1, "XInitDevices", &handler}));
    assert(registry.size() == 1);
    assert(registry.find("XAPI", 1) != nullptr);
    assert(registry.find("XAPI", 2) == nullptr);
    assert(!registry.add({"XAPI", 1, "Duplicate", &handler}));
    assert(!registry.add({"XAPI", 2, "NoHandler", nullptr}));
    assert(!registry.add({"", 3, "NoLibrary", &handler}));
    assert(!registry.add({"XAPI", 0, "NoOrdinal", &handler}));

    return 0;
}
