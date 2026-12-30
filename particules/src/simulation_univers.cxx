#include "univers.hxx"
#include <random>

int main() {
    Univers uni(3, {});

    std::mt19937 engine(2026);
    std::uniform_real_distribution<double> distribution(0.0, 1.0);

    for (int i = 0; i < (1 << 3); i++) {
        double x = distribution(engine), y = distribution(engine), z = distribution(engine);
        Particule part_i(1.0, Vecteur(x, y, z), Vecteur(0.0, 0.0, 0.0), i, 0, Vecteur(0.0, 0.0, 0.0));
        uni.ajouterParticule(part_i);
    }

    uni.simuler(1, 10);
}