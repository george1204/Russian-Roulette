#ifndef SKILL_H
#define SKILL_H

#include <string>

// Skill class to represent a skill in the linked list
class Skill {
public:
    std::string skillName;  // Name of the skill
    int casts;              // Remaining casts of the skill
    Skill* next;            // Pointer to the next skill in the linked list

    // Constructor
    Skill(const std::string& skillName, int casts)
        : skillName(skillName), casts(casts), next(nullptr) {}

    // Destructor (Not strictly necessary, but it will help to clean up the list when the object is destroyed)
    ~Skill() {}
};

#endif
