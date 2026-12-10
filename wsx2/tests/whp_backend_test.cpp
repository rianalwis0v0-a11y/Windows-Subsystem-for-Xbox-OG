#include "../common/hypervisor/whp_backend.hpp"

#include <cassert>

int main() {
    const auto result = wsx::whp::probe();
    assert(result.availability == wsx::whp::Availability::Available ||
           result.availability == wsx::whp::Availability::HypervisorNotPresent ||
           result.availability == wsx::whp::Availability::UnsupportedPlatform ||
           result.availability == wsx::whp::Availability::QueryFailed ||
           result.availability == wsx::whp::Availability::ApiUnavailable);
    assert(wsx::whp::availability_name(result.availability) != nullptr);
    return 0;
}
