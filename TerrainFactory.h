#ifndef TERRAINFACTORY_H
#define TERRAINFACTORY_H

#include "Terrain.h"

class TerrainFactory {
public:
    virtual Terrain* createTerrain() const = 0;

    virtual ~TerrainFactory() = default;
};

class SeaFactory : public TerrainFactory {
public:
    Terrain* createTerrain() const override;
};

class PlainFactory : public TerrainFactory {
public:
    Terrain* createTerrain() const override;
};

class ForestFactory : public TerrainFactory {
public:
    Terrain* createTerrain() const override;
};

class MountainFactory : public TerrainFactory {
public:
    Terrain* createTerrain() const override;
};

class DesertFactory : public TerrainFactory {
public:
    Terrain* createTerrain() const override;
};

#endif
