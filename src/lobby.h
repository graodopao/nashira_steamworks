#pragma once
#include <string>
#include <vector>

namespace nashira {
    class LobbyServer {
    public:
        struct Lobby {
            std::string name{};

            void join();
            void leave();
        };

        static void refresh_available_lobbies();

        /// Remember to call refresh_available_lobbies first. This returns a ready-made list, so using it every frame, even while waiting for the lobby results to come in, isn't a big of a deal
        static std::vector<Lobby> get_available_lobbies();

    private:
        struct SteamListener;

        static bool refreshing;
        static std::vector<Lobby> latest_lobby_list;
    };
}
