#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <chrono>

struct Player {
    int fd = -1;
    std::string recv_buffer;
    std::string send_buffer;
    
    std::string nick;
    int room_id = -1; // Value -1 represents lobby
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
    int id = -1;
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
    int next_room_id = 0;
    // ... dictionary; - database of passwords loaded at server startup

    GameWorld();
};