CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic

TARGET = main
OBJECTS = main.o Terrain.o TerrainFactory.o PerlinNoise.o WorldMap.o

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

main.o: main.cpp WorldMap.h Terrain.h
	$(CXX) $(CXXFLAGS) -c main.cpp -o main.o

Terrain.o: Terrain.cpp Terrain.h
	$(CXX) $(CXXFLAGS) -c Terrain.cpp -o Terrain.o

TerrainFactory.o: TerrainFactory.cpp TerrainFactory.h Terrain.h
	$(CXX) $(CXXFLAGS) -c TerrainFactory.cpp -o TerrainFactory.o

PerlinNoise.o: PerlinNoise.cpp PerlinNoise.h
	$(CXX) $(CXXFLAGS) -c PerlinNoise.cpp -o PerlinNoise.o

WorldMap.o: WorldMap.cpp WorldMap.h TerrainFactory.h Terrain.h PerlinNoise.h
	$(CXX) $(CXXFLAGS) -c WorldMap.cpp -o WorldMap.o

clean:
	rm -f $(OBJECTS) $(TARGET)
