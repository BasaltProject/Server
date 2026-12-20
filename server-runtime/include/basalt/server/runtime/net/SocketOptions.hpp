#pragma once

#include <cstddef>
#include <cstdint>
#include <span>

namespace basalt::server::runtime::net {

/// Sets TCP_NODELAY on an accepted socket, as netty does for vanilla; false when the system refused.
[[nodiscard]] bool setTcpNoDelay(std::int64_t handle, bool enabled) noexcept;

/// What the socket reports for TCP_NODELAY, false when it cannot be read.
[[nodiscard]] bool tcpNoDelay(std::int64_t handle) noexcept;

/// Makes a blocking read give up after this long; zero removes the limit.
[[nodiscard]] bool setReceiveTimeout(std::int64_t handle, std::int32_t millis) noexcept;

/// Copies what has arrived without consuming it, waiting for the first byte; zero when nothing can be read.
[[nodiscard]] std::size_t peekSocket(std::int64_t handle, std::span<std::uint8_t> into) noexcept;

/// Ends both directions, waking a thread blocked on the socket without releasing its descriptor.
void shutdownSocket(std::int64_t handle) noexcept;

} // namespace basalt::server::runtime::net
