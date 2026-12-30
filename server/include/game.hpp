#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <chrono>
#include <unordered_set>
#include <array>

inline constexpr int NO_ROOM = -1;
inline constexpr int LOBBY_ID = 0;

/*
    categories[0] - countries
    categories[1] - cities
    categories[2] - animals
    categories[3] - plants
    categories[4] - names
    categories[5] - professions
*/

struct Dictionary {
    std::array<std::unordered_set<std::string>, 6> categories;
    std::vector<std::string> letters = {
        "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l",
        "ł", "m", "n", "o", "p", "r", "s", "t", "u", "w", "z"
    };
};


struct Player {
    int fd = -1;
    std::string recv_buffer;
    std::string send_buffer;
    
    std::string nick;
    int room_id = NO_ROOM; 
    int score = 0;
    bool has_submitted = false; // Player has already submitted the answers
    int idle_rounds = 0;
    bool is_waiting = false;   // Player is waiting for the next round
};


enum class RoomState {
    WAITING,
    IN_ROUND,
    GRACE_PERIOD,
    ROUND_PAUSE
};


struct Room {
    int id = LOBBY_ID;
    std::string name;
    int total_rounds = 1;
    int current_round = 0;
    
    std::vector<std::string> used_letters;
    std::string current_letter;
    std::vector<int> players_fd;
    std::unordered_map<int, std::vector<std::string>> round_answers;
    RoomState state = RoomState::WAITING;
    std::chrono::steady_clock::time_point deadline;
};


struct GameWorld {
    std::unordered_map<int, Player> players;
    std::unordered_map<int, Room> rooms;
    int next_room_id = 1;
    Dictionary dict;

    GameWorld();
};

int loading_data(std::array<std::unordered_set<std::string>, 6>& categories);

void remove_player_from_room(GameWorld& game_world, int cfd, int room_id, bool move_to_lobby);

void remove_room(GameWorld& game_world, int room_id);