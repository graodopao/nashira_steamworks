#pragma once
#include <cstdint>

#include "packet_io.h"

namespace nashira {
    using RPCHandler = void(*)(PacketIO& packet);
    inline std::vector<RPCHandler> handlers;

    template<auto Function>
    struct RPC;

    template <typename... Args, void (*Function)(Args...)>
    struct RPC<Function> {
        inline static uint32_t id{0};

        static void run_and_broadcast(Args... args) {
            PacketIO io{};

            Function(args...);
        }


        static void receive(PacketIO& packet) {
            std::tuple<Args...> args{};

            if (std::apply([&](auto&... arg) { return (packet.read(arg) && ...);}, args)) {
                std::apply(Function, args);
            }
        }
    };

    template <auto Function>
    void register_rpc() {
        RPC<Function>::id = static_cast<__uint32_t>(handlers.size()) ;
        handlers.push_back(RPC<Function>::receive);
    }

    template <auto ...Functions>
    void register_rpcs() {
        (register_rpc<Functions>(), ...);
    }


}
