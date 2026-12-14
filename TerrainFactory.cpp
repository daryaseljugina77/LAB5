#include "TerrainFactory.h"

using namespace std;

Terrain* SeaFactory::createTerrain() const {
    return new Sea;
}

Terrain* PlainFactory::createTerrain() const {
    return new Plain;
}

Terrain* ForestFactory::createTerrain() const {
    return new Forest;
}

Terrain* MountainFactory::createTerrain() const {
    return new Mountain;
}

Terrain* DesertFactory::createTerrain() const {
    return new Desert;
}
