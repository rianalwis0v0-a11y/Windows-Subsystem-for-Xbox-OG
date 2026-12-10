#include "../common/guest/utility_vm.hpp"
#include "../common/guest/integration_protocol.hpp"

#include <cassert>

int main() {
    using namespace wsx::guest;

    UtilityVmConfig config{"xbox-dev", 256, 1};
    assert(validate(config).valid);
    assert(backend_name(config.backend) != nullptr);
    assert(state_name(VmState::Defined) != nullptr);

    config.name = "";
    assert(!validate(config).valid);
    config.name = "xbox dev";
    assert(!validate(config).valid);
    config.name = "xbox-dev";
    config.memory_mb = 32;
    assert(!validate(config).valid);
    config.memory_mb = 256;
    config.virtual_processors = 3;
    assert(!validate(config).valid);

    MessageHeader header{};
    assert(header.protocol_major == 1);
    assert(header.payload_size == 0);
    return 0;
}
