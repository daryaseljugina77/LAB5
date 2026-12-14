#include "Terrain.h"

using namespace std;

char Sea::getSymbol() const {
    return '~';
}

string Sea::getName() const {
    return "Море";
}

string Sea::getColor() const {
    return "\033[34m";
}

char Plain::getSymbol() const {
    return '.';
}

string Plain::getName() const {
    return "Равнина";
}

string Plain::getColor() const {
    return "\033[92m";
}

char Forest::getSymbol() const {
    return 'T';
}

string Forest::getName() const {
    return "Лес";
}

string Forest::getColor() const {
    return "\033[32m";
}

char Mountain::getSymbol() const {
    return '^';
}

string Mountain::getName() const {
    return "Горы";
}

string Mountain::getColor() const {
    return "\033[37m";
}

char Desert::getSymbol() const {
    return ':';
}

string Desert::getName() const {
    return "Пустыня";
}

string Desert::getColor() const {
    return "\033[33m";
}
