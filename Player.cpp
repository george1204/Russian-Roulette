#include "Player.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <array>

Player::Player(const std::string& name, int hitPoints, bool isUserControlled)
    : name(name), hitPoints(hitPoints), isUserControlled(isUserControlled), skillList(nullptr) {
    // Seed the random number generator
    std::srand(std::time(0));
}

Player::~Player() {
    clearSkills();  // Clean up the linked list when the player is destroyed
}

std::string Player::getName() const {
    return name;
}

void Player::decreaseHitPoints(int amount) {
    hitPoints -= amount;
}

bool Player::isAlive() const {
    return hitPoints > 0;
}

bool Player::isUser() const {
    return isUserControlled;
}

int Player::getHitPoints() {
    return hitPoints;
}

void Player::addSkill() {
    // Predefined skills list
    std::array<std::string, 5> predefinedSkills = {"Heal", "Foresee", "Shield", "Enhance", "Haste"};
    
    // Randomly select one of the predefined skills
    int randomIndex = std::rand() % predefinedSkills.size();
    std::string selectedSkill = predefinedSkills[randomIndex];

    // Check if the skill already exists in the list
    Skill* current = skillList;
    while (current != nullptr) {
        if (current->skillName == selectedSkill) {
            // If the skill exists, increase the remaining casts by 1
            current->casts += 1;
            std::cout << "Skill " << selectedSkill << " already exists. Remaining casts increased to " << current->casts << std::endl;
            return;  // Exit after increasing the cast
        }
        current = current->next;
    }

    // If the skill doesn't exist, append it to the end of the list
    Skill* newSkill = new Skill(selectedSkill, 1);  // 1 initial cast for new skills
    if (skillList == nullptr) {
        skillList = newSkill;  // If the list is empty, make the new skill the head
    } else {
        current = skillList;
        while (current->next != nullptr) {
            current = current->next;  // Traverse to the end of the list
        }
        current->next = newSkill;  // Append the new skill to the end
    }
    std::cout << "Skill added: " << selectedSkill << " with 1 remaining cast." << std::endl;
}

// Remove a skill by name from the linked list
void Player::removeSkill(const std::string& skillName) {
    Skill* current = skillList;
    Skill* previous = nullptr;

    while (current != nullptr) {
        if (current->skillName == skillName) {
            // Reduce the remaining casts by 1
            current->casts -= 1;
            
            std::cout << "Reduced casts for skill " << skillName << " to " << current->casts << std::endl;

            // If the casts become 0, remove the skill node
            if (current->casts == 0) {
                std::cout << "Casts for skill " << skillName << " reached 0." << std::endl;
                
                if (previous == nullptr) {  // We're removing the head node
                    skillList = current->next;
                } else {
                    previous->next = current->next;
                }
                delete current;  // Free the memory for the skill node
            }
            return;  // Exit after reducing casts or removing the node
        }
        previous = current;
        current = current->next;
    }

    std::cout << "Skill not found: " << skillName << std::endl;
}


// Display all the skills in the linked list
void Player::displaySkills() const {
    Skill* current = skillList;
    std::cout << "Player " << name << " has the following skills:" << std::endl;
    while (current != nullptr) {
        std::cout << "- " << current->skillName << " (x" << current->casts << " casts remaining)" << std::endl;
        current = current->next;
    }
}

// Clear all the skills from the list
void Player::clearSkills() {
    Skill* current = skillList;
    while (current != nullptr) {
        Skill* temp = current;
        current = current->next;
        delete temp;  // Free each node
    }
    skillList = nullptr;  // Set the head to nullptr
    std::cout << "All skills cleared." << std::endl;
}

// Check if a skill exists in the list with at least 1 remaining cast
bool Player::hasSkill(const std::string& skillName) const {
    Skill* current = skillList;
    while (current != nullptr) {
        if (current->skillName == skillName && current->casts > 0) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void Player::increaseStat(int index) {
    stats[index].increase();
}

int Player::getStatCount(int index) {
    return stats[index].getCount();
}

void Player::removeStat(int index) {
    stats[index].decrease();
}