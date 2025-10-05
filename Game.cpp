#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>

using namespace std;

Game::Game() : playerCount(0), userIndex(-1) {
    srand(static_cast<unsigned int>(time(0)));
}

void Game::addPlayer(const std::string& name, bool isAI) {
    int hitPoints = 5;  // Default hit points for a player
    Player* player = new Player(name, hitPoints, isAI);
    players.push_back(player);
    turnQueue.push(player);
    if (!isAI && userIndex == -1) {
        userIndex = playerCount;
    }
    playerCount++;
}

void Game::takeTurn(Player* currentPlayer) {
    if (revolver.isEmpty()) {
        revolver.reload();
    }
    cout << endl;

    if (currentPlayer->isUser()) {
        handleUserTurn(currentPlayer);
    } else {
        handleAITurn(currentPlayer);
    }

    // End the turn if the player has 0 health
    if (currentPlayer->getHitPoints() <= 0) {
        cout << currentPlayer->getName() << " is dead! Their turn is over." << endl;
        // Remove the player from the game or turn queue
    }
}

void Game::start() {
    // Welcome message
    int playerNum;
    cout << "Welcome to Russian Roulette! The Rules of the Game are as following:\n";
    cout << "Players take turn to decide whether to shoot themselves or another player.\n";
    cout << "The gun is filled with a random amount of real rounds and empty rounds.\n";
    cout << "There is 6 rounds of shot in total in the gun's chamber.\n";
    cout << "If the player shoot themselves with an empty round, they get to continue shooting themeselves or other players.\n";
    cout << "When all 6 shots are fired, the chamber reloads.\n";
    cout << "Each player has 3 hit points.\n";
    cout << "There are 6 different skills, you gain a skill at the beginning of your turn.\n";
    cout << "Last one standing wins.\n\n";
    cout << "How many players will be participating? (2 - 4): ";
    cin >> playerNum;

    if (playerNum < 2 || playerNum > 4) {
        cout << "Only 2 - 4 players are allowed.\n";
        cout << "Plase enter the amount of players: ";
        cin >> playerNum;
    }
    
    // Add players
    for (int i = 0; i < playerNum; i++) {
        int isControlled;
        string name;
        cout << "Please enter the name of the player: ";
        cin >> name;
        cout << "Is this player controlled by the user? (1 for Yes 2 for no): ";
        cin >> isControlled;
        
        while (isControlled < 1 || isControlled > 2) {
            cout << "Please enter a valid option: ";
            cin >> isControlled;
        }
        if (isControlled == 1) {
            addPlayer(name, true);
        } else {
            addPlayer(name, false);
        }
    }

    // Player take turns
    while (turnQueue.size() > 1) {
        Player* currentPlayer = turnQueue.front();
        currentPlayer->addSkill();
        turnQueue.pop();

        takeTurn(currentPlayer);

        if (currentPlayer->isAlive()) {
            turnQueue.push(currentPlayer);
        }
    }

    cout << "Game over! " << turnQueue.front()->getName() << " wins!";
}

void Game::displayBullets() {
    cout << "Real rounds: " << revolver.getRealRounds() << endl;
    cout << "Empty rounds: " << revolver.getFakeRounds() << endl;
}

void Game::displayPlayerHealth(int index) {
    cout << players[index - 1]->getName() << "'s remaining hit points: " << players[index - 1]->getHitPoints() << endl;
}

void Game::handleUserTurn(Player* currentPlayer) {
    if (currentPlayer->getHitPoints() <= 0) {
        cout << currentPlayer->getName() << " is dead.\n";
        return;
    }

    cout << "It's " << currentPlayer->getName() << "'s turn!" << endl;
    this_thread::sleep_for(chrono::seconds(1));

    // Handle user input
    cout << "Your current hit points: " << currentPlayer->getHitPoints() << endl;
    displayBullets();
    int choice = 0;
    cout << "Decide your fate! \n(1) to shoot yourself \n(2) to shoot other players\n";
    cout << "Utility: \nPress 3 to check bullets in the chamber\nPress 4 to check a player's remaining hit points\n";
    cout << "Press 5 to cast a skill\nPress 6 to check your skills.\n" << "Your choice: ";
    cin >> choice;

    while (choice < 1 || choice > 6) {
        cout << "Invalid choice! Please enter a valid option (1 - 6): ";
        cin >> choice;
    }

    bool hasteUsed = false;  // Track if haste is used during the turn

    if (choice == 1) {
        // Handle shooting self
        if (revolver.fire()) {
            if (currentPlayer->getStatCount(0) > 0) {
                currentPlayer->removeStat(0);
                cout << "You have shield. You negated the damage.\n";
                this_thread::sleep_for(chrono::seconds(1));
            } else {
                int damage = 1;
                if (currentPlayer->getStatCount(2) > 0) {
                    currentPlayer->removeStat(2);
                    damage = 2;
                }
                currentPlayer->decreaseHitPoints(damage);
                cout << "You shot yourself with a real round! Better luck next time." << endl;
                this_thread::sleep_for(chrono::seconds(1));
                if (currentPlayer->getHitPoints() <= 0) {
                    cout << currentPlayer->getName() << " has died from their own shot." << endl;
                    return;  // End the turn immediately if the player dies
                }

                // Consume Haste after a real shot
                if (currentPlayer->hasSkill("Haste") && !hasteUsed) {
                    currentPlayer->removeSkill("Haste");
                    currentPlayer->increaseStat(1);  // Haste grants another shot
                    hasteUsed = true;
                    cout << "You used Haste! Your turn continues." << endl;
                    this_thread::sleep_for(chrono::seconds(1));
                    takeTurn(currentPlayer);  // Give the player another turn
                    return;  // Exit after using Haste
                }
            }
        } else {
            cout << "You missed! No damage taken." << endl;
            this_thread::sleep_for(chrono::seconds(1));
            takeTurn(currentPlayer);  // Give the player another turn
        }
    } else if (choice == 2) {
        // Handle shooting other players
        int target;
        cout << "Choose your target: (1 - " << playerCount << "): ";
        cin >> target;

        while (target < 1 || target > playerCount || players[target - 1] == currentPlayer) {
            cout << "Invalid target! Choose a valid target (1 - " << playerCount << "): ";
            cin >> target;
        }

        if (revolver.fire()) {
            if (players[target - 1]->getStatCount(0) > 0) {
                cout << "Target has shield. They negated the damage.\n";
                players[target - 1]->removeStat(0);
                this_thread::sleep_for(chrono::seconds(1));
            } else {
                int damage = 1;
                if (currentPlayer->getStatCount(2) > 0) {
                    currentPlayer->removeStat(2);
                    damage = 2;
                }

                players[target - 1]->decreaseHitPoints(damage);
                cout << "Great shot! " << players[target - 1]->getName() << "'s hit point reduces by 1!" << endl;
                cout << players[target - 1]->getName() << "'s remaining hit points: " << players[target - 1]->getHitPoints() << endl;
                this_thread::sleep_for(chrono::seconds(1));

                // Check if the target player is dead
                if (players[target - 1]->getHitPoints() <= 0) {
                    cout << players[target - 1]->getName() << " has died." << endl;
                    // End their turn immediately if they're dead
                }

                // Consume Haste after missing a shot at another player
                if (currentPlayer->hasSkill("Haste") && !hasteUsed) {
                    currentPlayer->removeSkill("Haste");
                    currentPlayer->increaseStat(1);  // Haste grants another shot
                    hasteUsed = true;
                    cout << "You used Haste! Your turn continues." << endl;
                    this_thread::sleep_for(chrono::seconds(1));
                    takeTurn(currentPlayer);  // Give the player another turn
                    return;  // Exit after using Haste
                }
            }
        } else {
            cout << "You missed! Better luck next time!" << endl;
            this_thread::sleep_for(chrono::seconds(1));

            // Consume Haste after missing a shot at another player
            if (currentPlayer->hasSkill("Haste") && !hasteUsed) {
                currentPlayer->removeSkill("Haste");
                currentPlayer->increaseStat(1);  // Haste grants another shot
                hasteUsed = true;
                cout << "You used Haste! Your turn continues." << endl;
                this_thread::sleep_for(chrono::seconds(1));
                takeTurn(currentPlayer);  // Give the player another turn
                return;  // Exit after using Haste
            }
        }
    }
        else if (choice == 3) {
            // Display bullets in the chamber
            displayBullets();
            takeTurn(currentPlayer); // Ask for the next valid action
        }
        else if (choice == 4) {
            // Check another player's health
            int index;
            cout << "Please enter the index of the player to check their health (1 - " << playerCount << "): ";
            cin >> index;

            while (index < 1 || index > playerCount) {
                cout << "Invalid index! Please enter a valid index: ";
                cin >> index;
            }

            displayPlayerHealth(index);
            takeTurn(currentPlayer); // Ask for the next valid action
        } else if (choice == 5) {
            int option;
            cout << "\nPlease chose a skill to use:\n";
            cout << "Press 1 for heal (increase your hitpoint by 1, 5 is the max)\n";
            cout << "Press 2 for haste (Allow you to shoot twice if you miss your oponent or you shot yourself)\n";
            cout << "Press 3 for shield (block next shot)\n";
            cout << "Press 4 for enhance (increase the next shot's damage by 1)\n";
            cout << "Press 5 for foresee (check whether the next bullet is real or not)\n";
            cout << "Your option: ";
            cin >> option;
            cout << endl;

        if (choice < 1 || choice > 5) {
            cout << "Please enter a valid option: ";
            cin >> option;
            cout << endl;
        }

            // implement the option to allow user to cast skill
        if (option == 1) {
            if (currentPlayer->hasSkill("Heal")) {
                if (currentPlayer->getHitPoints() < 5) {
                    currentPlayer->removeSkill("Heal");
                    currentPlayer->decreaseHitPoints(-1);
                    cout << "You casted heal on yourself!\n";
                    this_thread::sleep_for(chrono::seconds(1));
                    cout << "Your current hit point is: " << currentPlayer->getHitPoints() << endl << endl;
                    this_thread::sleep_for(chrono::seconds(1));
                    takeTurn(currentPlayer);
                } else {
                    cout << "You are at max health!\n";
                    this_thread::sleep_for(chrono::seconds(1));
                    takeTurn(currentPlayer);
                }
            } else {
                cout << "You don't have heals left!\n";
                this_thread::sleep_for(chrono::seconds(1));
                takeTurn(currentPlayer);
            }
        } else if (option == 2) {
            if (currentPlayer->hasSkill("Haste")) {
                currentPlayer->removeSkill("Haste");
                currentPlayer->increaseStat(1);
                cout << "You casted haste on yourself!\n";
                this_thread::sleep_for(chrono::seconds(1));
                cout << endl;
                takeTurn(currentPlayer);
            } else {
                cout << "You don't have any haste left!\n";
                this_thread::sleep_for(chrono::seconds(1));
                cout << endl;
                takeTurn(currentPlayer);
            }
        } else if (option == 3) {
            if (currentPlayer->hasSkill("Shield")) {
                currentPlayer->removeSkill("Shield");
                currentPlayer->increaseStat(0);
                cout << "You casted shield on yourself!\n";
                this_thread::sleep_for(chrono::seconds(1));
                cout << endl;
                takeTurn(currentPlayer);
            } else {
                cout << "You don't have any shield left!\n";
                this_thread::sleep_for(chrono::seconds(1));
                cout << endl;
                takeTurn(currentPlayer);
            }
        } else if (option == 4) {
            if (currentPlayer->hasSkill("Enhance")) {
                currentPlayer->removeSkill("Enhance");
                currentPlayer->increaseStat(2);
                cout << "You casted enhance on yourself!\n";
                this_thread::sleep_for(chrono::seconds(1));
                cout << endl;
                takeTurn(currentPlayer);
            } else {
                cout << "You don't have any enhance left!\n";
                this_thread::sleep_for(chrono::seconds(1));
                cout << endl;
                takeTurn(currentPlayer);
            } 
        } else if (option == 5) {
            if (currentPlayer->hasSkill("Foresee")) {
                currentPlayer->removeSkill("Foresee");
                if (revolver.getNextRound()) {
                    cout << "The next round is real.\n";
                    this_thread::sleep_for(chrono::seconds(1));
                    cout << endl;
                    takeTurn(currentPlayer);
                } else {
                    cout << "The next round is empty.\n";
                    this_thread::sleep_for(chrono::seconds(1));
                    cout << endl;
                    takeTurn(currentPlayer);
                }
            } else {
                cout << "You don't have any foresee left!\n";
                this_thread::sleep_for(chrono::seconds(1));
                cout << endl;
                takeTurn(currentPlayer);
            }
        }
    } else if (choice == 6) {
        currentPlayer->displaySkills();
        cout << endl;
        takeTurn(currentPlayer);
    }
}

void Game::handleAITurn(Player* currentPlayer) {
    if (currentPlayer->getHitPoints() <= 0) {
        cout << currentPlayer->getName() << " is died.\n";
        return;
    }

    // AI's turn logic
    cout << currentPlayer->getName() << " is taking their turn." << endl;
    displayBullets();
    this_thread::sleep_for(chrono::seconds(1));

    // Handle heal skill if available
    if (currentPlayer->hasSkill("Heal") && currentPlayer->getHitPoints() < 5) {
        currentPlayer->removeSkill("Heal");
        currentPlayer->decreaseHitPoints(-1);
        cout << currentPlayer->getName() << " casted heal!\n";
        this_thread::sleep_for(chrono::seconds(1));
        cout << currentPlayer->getName() << "'s current hit point is: " << currentPlayer->getHitPoints() << endl << endl;
        this_thread::sleep_for(chrono::seconds(1));                    
    }

    // Handle shield skill if available
    if (currentPlayer->hasSkill("Shield")) {
        currentPlayer->removeSkill("Shield");
        currentPlayer->increaseStat(0);
        cout << currentPlayer->getName() << " casted shield!\n";
        this_thread::sleep_for(chrono::seconds(1));
        cout << currentPlayer->getName() << "'s current shield is: " << currentPlayer->getStatCount(0) << endl << endl;
        this_thread::sleep_for(chrono::seconds(1));                    
    }

    // Handle haste skill if available
    if (currentPlayer->hasSkill("Haste")) {
        currentPlayer->removeSkill("Haste");
        currentPlayer->increaseStat(1);
        cout << currentPlayer->getName() << " casted haste!\n";
        this_thread::sleep_for(chrono::seconds(1));
        cout << currentPlayer->getName() << "'s current haste is: " << currentPlayer->getStatCount(0) << endl << endl;
        this_thread::sleep_for(chrono::seconds(1));                    
    }

    bool hasteUsed = false;  // Track if haste is used during the turn

    // Handle foresee skill if available
    if (currentPlayer->hasSkill("Foresee") && revolver.getFakeRounds() == 0) {
        currentPlayer->removeSkill("Foresee");
        cout << currentPlayer->getName() << " casted foresee!\n"; 
        this_thread::sleep_for(chrono::seconds(1));
        bool isReal = revolver.getNextRound();
        cout << "The next round is " << (isReal ? "real" : "empty") << ".\n"; // debug purpose
        this_thread::sleep_for(chrono::seconds(1));

        vector<Player*> remainingPlayers;
        for (Player* p : players) {
            if (p != currentPlayer && p->isAlive()) {
                remainingPlayers.push_back(p);
            }
        }

        if (isReal) {
            aiShootOther(currentPlayer, remainingPlayers, hasteUsed);
        } else {
            aiShootSelf(currentPlayer, hasteUsed);
        }
        return; // Don't continue further actions, as we just performed a shot or action
    }

    // Handle AI's actions (shooting self or other players)
    aiShootSelf(currentPlayer, hasteUsed);  // Pass hasteUsed to check if haste is consumed

    if (revolver.getFakeRounds() <= revolver.getRealRounds()) {
        vector<Player*> remainingPlayers;
        for (Player* p : players) {
            if (p != currentPlayer && p->isAlive()) {
                remainingPlayers.push_back(p);
            }
        }
        aiShootOther(currentPlayer, remainingPlayers, hasteUsed);
    }

    // After shooting or missing, check for Haste
    if (currentPlayer->hasSkill("Haste") && !hasteUsed) {
        currentPlayer->removeSkill("Haste");
        currentPlayer->increaseStat(1);  // Haste grants another shot
        hasteUsed = true;
        cout << currentPlayer->getName() << " used Haste! Their turn continues." << endl;
        this_thread::sleep_for(chrono::seconds(1));
        takeTurn(currentPlayer);  // Give the AI another turn
    }
}


void Game::aiShootOther(Player* currentPlayer, vector<Player*> remainingPlayers, bool& hasteUsed) {
    if (!remainingPlayers.empty()) {
        int targetIndex = rand() % remainingPlayers.size();
        Player* target = remainingPlayers[targetIndex];

        if (revolver.getFakeRounds() == 0) {
            if (currentPlayer->hasSkill("Enhance")) {
                currentPlayer->removeSkill("Enhance");
                currentPlayer->increaseStat(2);  // Enhance increases damage
                cout << currentPlayer->getName() << " used Enhance!\n";
                this_thread::sleep_for(chrono::seconds(1));
            }
        }

        cout << currentPlayer->getName() << " shoots " << target->getName() << "!" << endl;
        this_thread::sleep_for(chrono::seconds(1));

        int damage = 1;
        if (currentPlayer->getStatCount(2) > 0) {
            currentPlayer->removeStat(2);
            damage = 2;  // Apply enhance damage if available
        }

        if (revolver.fire()) {
            if (target->getStatCount(0) > 0) {
                cout << target->getName() << " has shield! They negated the damage.\n";
                target->removeStat(0);  // Remove shield
                this_thread::sleep_for(chrono::seconds(1));
            } else {
                target->decreaseHitPoints(damage);
                cout << "Great shot! " << currentPlayer->getName() << " shot " << target->getName() << "!" << endl;
                cout << target->getName() << "'s remaining hit points: " << target->getHitPoints() << endl;
                this_thread::sleep_for(chrono::seconds(1));

                // Check if the target player is dead
                if (target->getHitPoints() <= 0) {
                    cout << target->getName() << " has died." << endl;
                    // End their turn immediately if they're dead
                }
            }

            // If Haste is available, continue the turn
            if (currentPlayer->getStatCount(1) > 0 && !hasteUsed) {
                cout << currentPlayer->getName() << " has haste. Their turn continues.\n";
                currentPlayer->removeStat(1);  // Consume haste
                hasteUsed = true; // Set hasteUsed to true
                this_thread::sleep_for(chrono::seconds(1));
                takeTurn(currentPlayer);  // Continue the turn for one more shot
            }
        } else {
            cout << currentPlayer->getName() << " missed!" << endl;
            this_thread::sleep_for(chrono::seconds(1));

            // If Haste is available, continue the turn
            if (currentPlayer->getStatCount(1) > 0 && !hasteUsed) {
                cout << currentPlayer->getName() << " has haste. Their turn continues.\n";
                currentPlayer->removeStat(1);  // Consume haste
                hasteUsed = true; // Set hasteUsed to true
                this_thread::sleep_for(chrono::seconds(1));
                takeTurn(currentPlayer);  // Continue the turn for one more shot
            }
        }
    }
}

void Game::aiShootSelf(Player* currentPlayer, bool& hasteUsed) {
    if (revolver.fire()) {
        if (currentPlayer->getStatCount(0) > 0) {
            cout << currentPlayer->getName() << " has shield! They negated the damage!\n";
        } else {
            currentPlayer->decreaseHitPoints(1);
            cout << currentPlayer->getName() << " shot themselves!" << endl;
            cout << currentPlayer->getName() << "'s remaining hit points: " << currentPlayer->getHitPoints() << endl;
            this_thread::sleep_for(chrono::seconds(1));
        }

        if (currentPlayer->getHitPoints() <= 0) {
            cout << currentPlayer->getName() << " has died.\n";
            return; // End their turn if they are dead
        }

        // If Haste is available, continue the turn
        if (currentPlayer->getStatCount(1) > 0 && !hasteUsed) {
            cout << currentPlayer->getName() << " has haste. Their turn continues.\n";
            currentPlayer->removeStat(1);  // Consume haste
            hasteUsed = true; // Set hasteUsed to true
            this_thread::sleep_for(chrono::seconds(1));
            takeTurn(currentPlayer); // Continue the turn for one more shot
        }
    } else {
        cout << currentPlayer->getName() << " missed!" << endl;
        this_thread::sleep_for(chrono::seconds(1));

        // If the AI missed, they do not consume Haste
        takeTurn(currentPlayer); // Continue the turn for one more shot (without using haste)
    }
}
