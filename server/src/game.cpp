#include "game.hpp"

GameWorld::GameWorld(){
    Room lobby;
    lobby.name = "lobby";

    rooms[lobby.id] = lobby;
}

