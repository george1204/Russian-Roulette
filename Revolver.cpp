#include "Revolver.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

// Revolver implementation

Revolver::Revolver() {
    reload();
}

void Revolver::reload() {
    std::stack<bool> temp;
    std::srand(std::time(0));

    // Reset counts
    realRounds = 0;
    fakeRounds = 0;

    // Simulate the chambers with 1 bullet and 5 empty spots
    for (int i = 0; i < 6; ++i) {
        bool isRealRound = (i == std::rand() % 6);  // Randomly place one bullet
        temp.push(isRealRound);

        if (isRealRound) {
            realRounds++;
        } else {
            fakeRounds++;
        }
    }

    chambers = temp;
    std::cout << "Reload complete" << std::endl;
}

bool Revolver::fire() {
    if (chambers.empty()) {
        reload();  // Reload if no more chambers
    }

    bool shot = chambers.top();
    chambers.pop();

    if (shot) {
        realRounds--;
    } else {
        fakeRounds--;
    }

    return shot;
}

int Revolver::getRealRounds() const {
    return realRounds;
}

int Revolver::getFakeRounds() const {
    return fakeRounds;
}

bool Revolver::isEmpty() const {
    return realRounds == 0 && fakeRounds == 0;
}

bool Revolver::getNextRound() const {
    return chambers.top();
}