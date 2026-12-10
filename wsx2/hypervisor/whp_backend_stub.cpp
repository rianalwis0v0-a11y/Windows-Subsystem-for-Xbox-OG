#include "whp_backend.hpp"

namespace wsx::whp {

ProbeResult probe() noexcept {
    return {Availability::UnsupportedPlatform, 0};
}

SmokeResult run_partition_smoke_test() noexcept {
    return {false, 0, "WHP is supported only by the 64-bit Windows backend"};
}

const char* availability_name(Availability value) noexcept {
    switch (value) {
    case Availability::Available: return "available";
    case Availability::HypervisorNotPresent: return "hypervisor-not-present";
    case Availability::ApiUnavailable: return "api-unavailable";
    case Availability::UnsupportedPlatform: return "unsupported-platform";
    case Availability::QueryFailed: return "query-failed";
    }
    return "unknown";
}

} // namespace wsx::whp
