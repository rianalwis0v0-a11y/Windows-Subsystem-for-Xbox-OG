#include "oxos_boot.hpp"
#include <cassert>

int main() {
    wsx::boot::OxosBootConfig config{};
    assert(!wsx::boot::validate(config).valid);

    config.image_path = "oxos-kernel.elf";
    config.format = wsx::boot::KernelImageFormat::Elf64;
    config.load_address = 0x100000;
    config.entry_point = 0x100000;
    config.image_size_limit = 16 * 1024 * 1024;
    const auto result = wsx::boot::validate(config);
    assert(result.valid);
}
