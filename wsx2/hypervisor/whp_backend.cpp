#include "whp_backend.hpp"

#if !defined(_WIN32) || !defined(_WIN64)
#error "The native WHP backend is built only for 64-bit Windows."
#endif

#include <Windows.h>
#include <WinHvPlatform.h>

namespace wsx::whp {
namespace {

SmokeResult fail(const char* stage, HRESULT hr, WHV_PARTITION_HANDLE partition,
                 bool vp_created, bool memory_mapped, void* memory) noexcept {
    if (partition && vp_created) {
        (void)WHvDeleteVirtualProcessor(partition, 0);
    }
    if (partition && memory_mapped) {
        (void)WHvUnmapGpaRange(partition, 0, 4096);
    }
    if (memory) {
        (void)VirtualFree(memory, 0, MEM_RELEASE);
    }
    if (partition) {
        (void)WHvDeletePartition(partition);
    }
    return {false, static_cast<long>(hr), stage};
}

} // namespace

ProbeResult probe() noexcept {
    WHV_CAPABILITY capability{};
    UINT32 written = 0;
    const HRESULT hr = WHvGetCapability(
        WHvCapabilityCodeHypervisorPresent,
        &capability,
        sizeof(capability),
        &written);

    if (FAILED(hr)) {
        return {Availability::QueryFailed, static_cast<long>(hr)};
    }
    if (written < sizeof(BOOL)) {
        return {Availability::QueryFailed, 0};
    }
    if (!capability.HypervisorPresent) {
        return {Availability::HypervisorNotPresent, 0};
    }
    return {Availability::Available, 0};
}

SmokeResult run_partition_smoke_test() noexcept {
    const ProbeResult availability = probe();
    if (availability.availability != Availability::Available) {
        return {false, availability.native_code, "WHP capability check"};
    }

    WHV_PARTITION_HANDLE partition = nullptr;
    HRESULT hr = WHvCreatePartition(&partition);
    if (FAILED(hr)) {
        return {false, static_cast<long>(hr), "WHvCreatePartition"};
    }

    const UINT32 processor_count = 1;
    hr = WHvSetPartitionProperty(
        partition,
        WHvPartitionPropertyCodeProcessorCount,
        &processor_count,
        sizeof(processor_count));
    if (FAILED(hr)) {
        return fail("WHvSetPartitionProperty(ProcessorCount)", hr,
                    partition, false, false, nullptr);
    }

    hr = WHvSetupPartition(partition);
    if (FAILED(hr)) {
        return fail("WHvSetupPartition", hr, partition, false, false, nullptr);
    }

    void* guest_memory = VirtualAlloc(
        nullptr, 4096, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!guest_memory) {
        return fail("VirtualAlloc guest page",
                    HRESULT_FROM_WIN32(GetLastError()),
                    partition, false, false, nullptr);
    }

    const auto map_flags = static_cast<WHV_MAP_GPA_RANGE_FLAGS>(
        WHvMapGpaRangeFlagRead |
        WHvMapGpaRangeFlagWrite |
        WHvMapGpaRangeFlagExecute);

    hr = WHvMapGpaRange(partition, guest_memory, 0, 4096, map_flags);
    if (FAILED(hr)) {
        return fail("WHvMapGpaRange", hr, partition, false, false, guest_memory);
    }

    hr = WHvCreateVirtualProcessor(partition, 0, 0);
    if (FAILED(hr)) {
        return fail("WHvCreateVirtualProcessor", hr,
                    partition, false, true, guest_memory);
    }

    (void)WHvDeleteVirtualProcessor(partition, 0);
    (void)WHvUnmapGpaRange(partition, 0, 4096);
    (void)VirtualFree(guest_memory, 0, MEM_RELEASE);
    (void)WHvDeletePartition(partition);
    return {true, 0, "complete"};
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
