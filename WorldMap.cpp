#include "WorldMap.h"
#include "TerrainFactory.h"
#include "PerlinNoise.h"
#include <iostream>
#include <stdexcept>
#include <utility>

using namespace std;

WorldMap::WorldMap(int width, int height) {
    if (width <= 0 || height <= 0 ||
        width > 200 || height > 200) {
        throw invalid_argument("Недопустимый размер карты");
    }

    this->width = width;
    this->height = height;

    createTerrains();

    cells.resize(height, vector<const Terrain*>(width, nullptr));
}

void WorldMap::createTerrains() {
    SeaFactory seaFactory;
    PlainFactory plainFactory;
    ForestFactory forestFactory;
    MountainFactory mountainFactory;
    DesertFactory desertFactory;

    const TerrainFactory* factories[] = {
        &seaFactory,
        &plainFactory,
        &forestFactory,
        &mountainFactory,
        &desertFactory
    };

    for (int i = 0; i < 5; i++) {
        unique_ptr<Terrain> terrain(factories[i]->createTerrain());
        terrains.push_back(move(terrain));
    }
}

const Terrain* WorldMap::selectTerrain(double elevation,
                                      double moisture) const {
    if (elevation < 0.40) {
        return terrains[0].get();
    }

    if (elevation > 0.60) {
        return terrains[3].get();
    }

    if (moisture < 0.40) {
        return terrains[4].get();
    }

    if (moisture > 0.60) {
        return terrains[2].get();
    }

    return terrains[1].get();
}

void WorldMap::generate(unsigned int seed) {
    PerlinNoise elevationNoise(seed);
    PerlinNoise moistureNoise(seed + 1);

    double scale = 0.12;

    // Определение ландшафта для каждой клетки карты
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double elevation = elevationNoise.noise(
                x * scale, y * scale
            );

            double moisture = moistureNoise.noise(
                x * scale, y * scale
            );

            cells[y][x] = selectTerrain(elevation, moisture);
        }
    }
}

void WorldMap::print() const {
    if (cells[0][0] == nullptr) {
        cout << "Карта ещё не сгенерирована." << endl;
        return;
    }

    cout << "\nСгенерированная карта мира ("
         << width << " x " << height << "):\n\n";

    cout << '+';
    for (int x = 0; x < width * 2; x++) {
        cout << '-';
    }
    cout << '+' << endl;

    for (int y = 0; y < height; y++) {
        cout << '|';

        // Два символа на клетку для сохранения пропорций
        for (int x = 0; x < width; x++) {
            cout << cells[y][x]->getColor()
                 << cells[y][x]->getSymbol()
                 << cells[y][x]->getSymbol()
                 << "\033[0m";
        }

        cout << '|' << endl;
    }

    cout << '+';
    for (int x = 0; x < width * 2; x++) {
        cout << '-';
    }
    cout << '+' << endl;

    cout << "\nУсловные обозначения:\n";

    for (int i = 0; i < 5; i++) {
        cout << terrains[i]->getColor()
             << terrains[i]->getSymbol()
             << terrains[i]->getSymbol()
             << "\033[0m"
             << " - " << terrains[i]->getName()
             << endl;
    }
}
