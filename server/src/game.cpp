#include <fstream>
#include <string>
#include <iostream>
#include <algorithm>
#include "game.hpp"

GameWorld::GameWorld(){
    Room lobby;
    lobby.name = "lobby";

    rooms[lobby.id] = lobby;
}


int loading_data(std::array<std::unordered_set<std::string>, 6>& categories){
    std::string files[6] = {
        "data/countries.txt",
        "data/cities.txt",
        "data/animals.txt",
        "data/plants.txt",
        "data/names.txt",
        "data/professions.txt"
    };

    for (int i = 0; i < 6; i++){
        std::ifstream file(files[i]);

        if (!file.is_open()){
            std::cerr << "[ERROR]: Failed to open " << files[i] << '\n';
            return -1;
        }

        std::string line;
        while (std::getline(file, line)){
            categories[i].insert(line);
        }
    }

    return 0;
}


void remove_player_from_room(GameWorld& game_world, int cfd, int room_id, bool move_to_lobby){
    std::vector<int>& players_fd = game_world.rooms[room_id].players_fd;
    auto it = std::find(players_fd.begin(), players_fd.end(), cfd);
    if (it == players_fd.end()) return; 

    if (room_id != LOBBY_ID){
        game_world.rooms[room_id].round_answers.erase(cfd);
    }
    *it = players_fd.back();
    players_fd.pop_back();

    if (move_to_lobby){
        game_world.rooms[LOBBY_ID].players_fd.push_back(cfd);
        Player& player = game_world.players[cfd];
        player.has_submitted = false;
        player.idle_rounds = 0;
        player.is_waiting = false;
        player.room_id = LOBBY_ID;
        player.score = 0;
    }
}


void remove_room(GameWorld& game_world, int room_id){
    Room& room = game_world.rooms[room_id];

    if (!room.players_fd.empty()){
        // Sending a notification to the players that the room is closing 
        // and announcing the ranking
    }
    // Sending a notification to players in lobby that the room is closing
    // except for the players removed from the room

    std::vector<int> moved_players;
    while (!room.players_fd.empty()){
        int cfd = room.players_fd.back();
        moved_players.push_back(cfd);
        remove_player_from_room(game_world, cfd, room_id, true);
    }

    game_world.rooms.erase(room_id);

    // Function which sends the current list of the rooms to the moved players 
}