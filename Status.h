#ifndef STATUS_H
#define STATUS_H

#include <string>

class Status {
public:
    std::string statName;
    int count;

    Status(std::string name, int count) : statName(name), count(count) {}
    void increase() {
        count++;
    };
    int getCount() {
        return count;
    }
    std::string getName() {
        return statName;
    }
    void decrease() {
        count--;
    }
};

#endif