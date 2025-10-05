#ifndef GAME_H
#define GAME_H

#include <iostream>
#include <queue>
#include <stack>
#include <vector>
#include "Player.h"
#include "Revolver.h"

class Game {
private:
    std::queue<Player*> turnQueue;  // To manage player turns
    Revolver revolver;              // The revolver with bullets
    std::vector<Player*> players;   // List of players (user and AI)
    int playerCount;                // Number of players
    int userIndex;                  // Index of the user-controlled player

public:
    Game();
    void start();
    void addPlayer(const std::string& name, bool isAI);
    void takeTurn(Player* currentPlayer);
    void handleUserTurn(Player* currentPlayer);
    void displayBullets();
    void displayPlayerHealth(int playerIndex);
    void handleAITurn(Player* currentPlayer);
    void aiShootOther(Player *currentPlayer, std::vector<Player*> remainingPlayers, bool& hasteUsed);
    void aiShootSelf(Player *currentPlayer, bool& hasteUsed);
};

#endif
