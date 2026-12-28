#include "packet_io.h"

#include <cstdint>
#include <cstring>


using namespace nashira;

template <typename T> requires std::is_arithmetic_v<T>
void PacketIO::write(const T value) {
    const std::size_t old_size = bytes.size();
    bytes.resize(old_size + sizeof(value));
    std::memcpy(bytes.data() + old_size, &value, sizeof(value));
}

template <typename T> requires std::is_arithmetic_v<T>
bool PacketIO::read(const T &value) {
    if (bytes.size() - position < sizeof(value)) return false;
    std::memcpy(&value, bytes.data() + position, sizeof(value));
    position += sizeof(value);
    return true;
}



