#pragma once

#include <cstdint>
#include <string>

namespace wsx::boot {

// The image format and entry-point contract must be confirmed from OXOS itself.
// Do not assume that an OXOS build is a Linux bzImage, PE image, or flat binary.
enum class KernelImageFormat {
    Unspecified,
    Elf64,
    PeCoff,
    RawBinary
};

struct OxosBootConfig {
    std::string image_path;
    KernelImageFormat format{KernelImageFormat::Unspecified};
    std::uint64_t load_address{};
    std::uint64_t entry_point{};
    std::uint64_t image_size_limit{};
    bool require_uefi{false};
};

struct OxosBootValidation {
    bool valid{};
    const char* reason{};
};

inline OxosBootValidation validate(const OxosBootConfig& config) noexcept {
    if (config.image_path.empty()) return {false, "OXOS kernel image path is required"};
    if (config.format == KernelImageFormat::Unspecified) return {false, "OXOS image format must be confirmed"};
    if (config.image_size_limit == 0) return {false, "OXOS image size limit must be specified"};
    if (config.entry_point == 0) return {false, "OXOS entry point must be specified"};
    if (config.load_address == 0) return {false, "OXOS load address must be specified"};
    return {true, "boot metadata is structurally valid; image loading is not implemented"};
}

} // namespace wsx::boot
