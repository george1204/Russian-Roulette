#ifndef REVOLVER_H
#define REVOLVER_H

#include <stack>

class Revolver {
private:
    std::stack<bool> chambers;  // True means bullet, False means empty chamber
    int realRounds;             // Number of real rounds (bullets)
    int fakeRounds;             // Number of fake rounds (empty chambers)

public:
    Revolver();
    bool fire();
    void reload();
    int getRealRounds() const;  // Get the number of real rounds
    int getFakeRounds() const;  // Get the number of fake rounds
    bool isEmpty() const;       // Check if the revolver is empty (no rounds left)
    bool getNextRound() const;
};

#endif
