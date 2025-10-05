#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Skill.h"
#include "Status.h"

class Player {
protected:
    std::string name;
    int hitPoints;
    bool isUserControlled;
    Skill* skillList;  // Pointer to the head of the linked list of skills
    std::vector<Status> stats = {Status("Shield", 0), Status("Haste", 0), Status("Enhance", 0)};

public:
    Player(const std::string& name, int hitPoints, bool isUserControlled);
    ~Player();  // Destructor to clean up the linked list of skills
    std::string getName() const;
    void decreaseHitPoints(int amount);
    bool isAlive() const;
    bool isUser() const;
    int getHitPoints();
    
    void addSkill();  // Add a skill to the list
    void removeSkill(const std::string& skillName);  // Remove a skill by name
    void displaySkills() const;  // Display all skills
    void clearSkills();  // Clear the skill list
    bool hasSkill(const std::string& skillName) const;  // Check if a skill exists in the list
    void increaseStat(int index);
    void removeStat(int index);
    int getStatCount(int index);
};

#endif
