#pragma once
#include <cstdint>
#include <unordered_map>

namespace nashira {
    class NetworkedEntityManager {

    public:

        struct NetworkIdentity {
            uint64_t owner;
            uint64_t network_id;

            explicit NetworkIdentity(const uint64_t network_owner, const uint64_t network_identity) : owner(network_owner), network_id(network_identity) {}
        };


        static NetworkIdentity reconstruct_network_identity(const uint64_t owner, const uint64_t network_id) {
            return NetworkIdentity(owner, network_id);
        }

        static NetworkIdentity new_network_identity(const uint64_t owner) {
            return NetworkIdentity(owner, ++id_counter);
        }

        static void broadcast_function() {

        }

    private:
        static uint64_t id_counter;

        std::unordered_map<uint64_t, NetworkIdentity> entity_map;
    };
}