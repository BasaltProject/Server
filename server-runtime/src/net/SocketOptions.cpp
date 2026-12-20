#include <basalt/server/runtime/net/SocketOptions.hpp>

#if defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <sys/time.h>
#endif

namespace basalt::server::runtime::net {
namespace {

#if defined(_WIN32)
using Handle = SOCKET;
using Value = const char*;
using Out = char*;
#else
using Handle = int;
using Value = const void*;
using Out = void*;
#endif

} // namespace

bool setTcpNoDelay(std::int64_t handle, bool enabled) noexcept {
    const int flag = enabled ? 1 : 0;
    return handle >= 0 && ::setsockopt(static_cast<Handle>(handle), IPPROTO_TCP, TCP_NODELAY,
                                       reinterpret_cast<Value>(&flag), sizeof(flag)) == 0;
}

bool setReceiveTimeout(std::int64_t handle, std::int32_t millis) noexcept {
#if defined(_WIN32)
    const DWORD value = static_cast<DWORD>(millis);
    return handle >= 0 && ::setsockopt(static_cast<Handle>(handle), SOL_SOCKET, SO_RCVTIMEO,
                                       reinterpret_cast<const char*>(&value), sizeof(value)) == 0;
#else
    timeval value{};
    value.tv_sec = millis / 1000;
    value.tv_usec = (millis % 1000) * 1000;
    return handle >= 0 &&
           ::setsockopt(static_cast<Handle>(handle), SOL_SOCKET, SO_RCVTIMEO, &value, sizeof(value)) == 0;
#endif
}

std::size_t peekSocket(std::int64_t handle, std::span<std::uint8_t> into) noexcept {
    if (handle < 0) {
        return 0;
    }
    const auto got = ::recv(static_cast<Handle>(handle), static_cast<char*>(static_cast<void*>(into.data())),
#if defined(_WIN32)
                            static_cast<int>(into.size()), MSG_PEEK);
#else
                            into.size(), MSG_PEEK);
#endif
    return got > 0 ? static_cast<std::size_t>(got) : 0;
}

void shutdownSocket(std::int64_t handle) noexcept {
    if (handle < 0) {
        return;
    }
#if defined(_WIN32)
    ::shutdown(static_cast<Handle>(handle), SD_BOTH);
#else
    ::shutdown(static_cast<Handle>(handle), SHUT_RDWR);
#endif
}

bool tcpNoDelay(std::int64_t handle) noexcept {
    int flag = 0;
#if defined(_WIN32)
    int size = sizeof(flag);
#else
    socklen_t size = sizeof(flag);
#endif
    return handle >= 0 &&
           ::getsockopt(static_cast<Handle>(handle), IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<Out>(&flag), &size) ==
               0 &&
           flag != 0;
}

} // namespace basalt::server::runtime::net
