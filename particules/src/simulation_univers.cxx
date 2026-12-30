#include "univers.hxx"
#include <random>
#include <chrono>

long long mesureur(int n, bool avec_reserve) {
    // On crée un univers vide de dimension 3
        Univers uni(3, {});
        if (avec_reserve) {
            uni.reserver(n);
        }

        // on initialise la génération aléatoire entre 0 et 1
        std::mt19937 engine(2026);
        std::uniform_real_distribution<double> distribution(0.0, 1.0);


        // on lance le timer pour la comparaison reserve ou non
        auto start = std::chrono::steady_clock::now();


        // on crée les n particules une par une et on les ajoute à l'univers
        for (int i = 0; i < n; i++) {
            double x = distribution(engine), y = distribution(engine), z = distribution(engine);
            Particule part_i(1.0, Vecteur(x, y, z), Vecteur(0.0, 0.0, 0.0), i, 0, Vecteur(0.0, 0.0, 0.0));
            uni.ajouterParticule(part_i);
        }

        auto end = std::chrono::steady_clock::now();

        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

        return duration.count();
}

int main() {
    for (int k = 3; k <= 8; k++) {

        int n = (1 << 3*k); // nombre de particules à générer
        
        std::cout << "Execution Time Without Reserve for k = " << k << ": "
                << mesureur(n, false)
                << " microseconds" << "\n";

        
        std::cout << "Execution Time With Reserve for k = " << k << ": "
                << mesureur(n, true)
                << " microseconds" << "\n";
    }
}