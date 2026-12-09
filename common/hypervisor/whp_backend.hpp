#pragma once

namespace wsx::whp {

enum class Availability {
    Available,
    HypervisorNotPresent,
    ApiUnavailable,
    UnsupportedPlatform,
    QueryFailed
};

struct ProbeResult {
    Availability availability;
    long native_code;
};

struct SmokeResult {
    bool success;
    long native_code;
    const char* stage;
};

ProbeResult probe() noexcept;

// Creates a one-vCPU WHP partition, maps one 4 KiB page, creates the vCPU,
// then tears everything down. It deliberately does not execute guest code.
SmokeResult run_partition_smoke_test() noexcept;

const char* availability_name(Availability value) noexcept;

} // namespace wsx::whp
