#ifndef WORLDMAP_H
#define WORLDMAP_H

#include <vector>
#include <memory>
#include "Terrain.h"

class WorldMap {
private:
    int width;
    int height;

    std::vector<std::unique_ptr<Terrain>> terrains;
    std::vector<std::vector<const Terrain*>> cells;

    void createTerrains();

    const Terrain* selectTerrain(double elevation,
                                 double moisture) const;

public:
    WorldMap(int width, int height);

    WorldMap(const WorldMap&) = delete;
    WorldMap& operator=(const WorldMap&) = delete;

    void generate(unsigned int seed);
    void print() const;
};

#endif
