#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>

namespace wsx::compat {

using Ordinal = std::uint16_t;
using HostHandler = void (*)();

struct Export {
    std::string library;
    Ordinal ordinal{};
    std::string name;
    HostHandler handler{};
};

// WSX2's Xbox guest-export registry, carried forward from WSX1.
// This stores dispatch metadata; it is not itself an XBE loader or CPU executor.
class GuestApiRegistry {
public:
    bool add(Export value);
    const Export* find(const std::string& library, Ordinal ordinal) const noexcept;
    std::size_t size() const noexcept { return exports_.size(); }

private:
    static std::string key(const std::string& library, Ordinal ordinal);
    std::unordered_map<std::string, Export> exports_;
};

} // namespace wsx::compat
