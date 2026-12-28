#include "lobby.h"

#include <string>
#include <steam/isteammatchmaking.h>

using namespace nashira;


void LobbyServer::Lobby::join() {
}

void LobbyServer::Lobby::leave() {
}

bool LobbyServer::refreshing{false};
std::vector<LobbyServer::Lobby> LobbyServer::latest_lobby_list{};


struct LobbyServer::SteamListener {
    CCallResult<SteamListener, LobbyMatchList_t> call_result_lobby{};

    // ReSharper disable once CppParameterMayBeConstPtrOrRef
    void on_lobby_list(LobbyMatchList_t* list, const bool io_failure) { // NOLINT(*-convert-member-functions-to-static)
        refreshing = false;
        if (io_failure) return;

        latest_lobby_list.clear();
        latest_lobby_list.reserve(list->m_nLobbiesMatching);

        for (int index{0}; index < list->m_nLobbiesMatching; index++) {
            const CSteamID lobby_id { SteamMatchmaking()->GetLobbyByIndex(index) };

            Lobby lobby {
                .name= SteamMatchmaking()->GetLobbyData(lobby_id, "name"),
            };

            if (lobby.name.empty()) {
                lobby.name = "Nameless Lobby";
            }

            latest_lobby_list.push_back(lobby);
        }


    }
};

void LobbyServer::refresh_available_lobbies() {
    if (refreshing) return;
    refreshing = true;

    static SteamListener listener{};
    listener.call_result_lobby.Set(SteamMatchmaking()->RequestLobbyList(), &listener, &SteamListener::on_lobby_list);
}

std::vector<LobbyServer::Lobby> LobbyServer::get_available_lobbies() {
    return latest_lobby_list;
}
