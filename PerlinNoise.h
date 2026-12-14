#ifndef PERLINNOISE_H
#define PERLINNOISE_H

class PerlinNoise {
private:
    int permutation[512];

    double fade(double t) const;
    double lerp(double a, double b, double t) const;
    double gradient(int hash, double x, double y) const;

public:
    explicit PerlinNoise(unsigned int seed);

    double noise(double x, double y) const;
};

#endif
