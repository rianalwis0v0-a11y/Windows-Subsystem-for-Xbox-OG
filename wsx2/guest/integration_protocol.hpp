#pragma once

#include <cstdint>

namespace wsx::guest {

// Versioned host/guest message envelope. Transport is intentionally abstract:
// a later implementation may use a private socket, shared memory, or a
// Hyper-V socket where the selected backend supports it.
inline constexpr std::uint16_t kProtocolMajor = 1;
inline constexpr std::uint16_t kProtocolMinor = 0;

enum class Channel : std::uint16_t {
    Control = 1,
    Storage = 2,
    Display = 3,
    Input = 4,
    Audio = 5
};

enum class MessageType : std::uint16_t {
    Hello = 1,
    HelloReply = 2,
    Shutdown = 3,
    Heartbeat = 4,
    StorageRequest = 10,
    DisplayUpdate = 20,
    InputEvent = 30,
    AudioPacket = 40
};

struct MessageHeader {
    std::uint16_t protocol_major{kProtocolMajor};
    std::uint16_t protocol_minor{kProtocolMinor};
    Channel channel{Channel::Control};
    MessageType type{MessageType::Hello};
    std::uint32_t payload_size{0};
    std::uint64_t sequence{0};
};

// This header defines the wire contract only. It performs no I/O and does not
// claim that a host/guest transport has been implemented.
static_assert(sizeof(MessageHeader) == 24);

} // namespace wsx::guest
