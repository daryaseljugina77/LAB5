#include "PerlinNoise.h"
#include <algorithm>
#include <cmath>
#include <random>

using namespace std;

PerlinNoise::PerlinNoise(unsigned int seed) {
    for (int i = 0; i < 256; i++) {
        permutation[i] = i;
    }

    // Перемешивание и дублирование таблицы перестановок
    mt19937 generator(seed);
    shuffle(permutation, permutation + 256, generator);

    for (int i = 0; i < 256; i++) {
        permutation[i + 256] = permutation[i];
    }
}

double PerlinNoise::fade(double t) const {
    return t * t * t * (t * (t * 6 - 15) + 10);
}

double PerlinNoise::lerp(double a, double b, double t) const {
    return a + t * (b - a);
}

double PerlinNoise::gradient(int hash, double x, double y) const {
    switch (hash % 8) {
        case 0:
            return x;
        case 1:
            return -x;
        case 2:
            return y;
        case 3:
            return -y;
        case 4:
            return (x + y) / sqrt(2.0);
        case 5:
            return (-x + y) / sqrt(2.0);
        case 6:
            return (x - y) / sqrt(2.0);
        default:
            return (-x - y) / sqrt(2.0);
    }
}

double PerlinNoise::noise(double x, double y) const {
    int X = static_cast<int>(floor(x)) & 255;
    int Y = static_cast<int>(floor(y)) & 255;

    x -= floor(x);
    y -= floor(y);

    double u = fade(x);
    double v = fade(y);

    // Определение градиентов в углах ячейки
    int aa = permutation[permutation[X] + Y];
    int ab = permutation[permutation[X] + Y + 1];
    int ba = permutation[permutation[X + 1] + Y];
    int bb = permutation[permutation[X + 1] + Y + 1];

    double g1 = gradient(aa, x, y);
    double g2 = gradient(ba, x - 1, y);
    double g3 = gradient(ab, x, y - 1);
    double g4 = gradient(bb, x - 1, y - 1);

    // Интерполяция по двум координатам
    double first = lerp(g1, g2, u);
    double second = lerp(g3, g4, u);

    double result = lerp(first, second, v);

    return clamp((result + 1.0) / 2.0, 0.0, 1.0);
}
