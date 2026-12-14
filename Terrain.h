#ifndef TERRAIN_H
#define TERRAIN_H

#include <string>

class Terrain {
public:
    virtual char getSymbol() const = 0;
    virtual std::string getName() const = 0;
    virtual std::string getColor() const = 0;

    virtual ~Terrain() = default;
};

class Sea : public Terrain {
public:
    char getSymbol() const override;
    std::string getName() const override;
    std::string getColor() const override;
};

class Plain : public Terrain {
public:
    char getSymbol() const override;
    std::string getName() const override;
    std::string getColor() const override;
};

class Forest : public Terrain {
public:
    char getSymbol() const override;
    std::string getName() const override;
    std::string getColor() const override;
};

class Mountain : public Terrain {
public:
    char getSymbol() const override;
    std::string getName() const override;
    std::string getColor() const override;
};

class Desert : public Terrain {
public:
    char getSymbol() const override;
    std::string getName() const override;
    std::string getColor() const override;
};

#endif
