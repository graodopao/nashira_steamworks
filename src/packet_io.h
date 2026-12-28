#pragma once
#include <vector>
#include <cstdint>

namespace nashira {
    class PacketIO {
    public:

        template <typename T> requires std::is_arithmetic_v<T>
        void write(const T value);

        template <typename T> requires std::is_arithmetic_v<T>
        bool read(const T &value);

    private:
        std::vector<std::byte> bytes{};
        size_t position{0};
    };
}
