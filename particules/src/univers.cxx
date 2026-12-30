#include "univers.hxx"
#include<fstream>
#include<iomanip>

#pragma region CONSTRUCTEUR

Univers::Univers(int dimension,  std::vector<Particule> particules)
    : dimension(dimension), particules(particules) {
}

#pragma endregion

#pragma region METHODES GET SET ADD

int Univers::getDimension() const {
    return dimension;
}

void Univers::setDimension(int d) {
    dimension = d;
}

std::size_t Univers::getNbParticules() const {
    return particules.size();
}

const std::vector<Particule>& Univers::getParticules() const {
    return particules;
}

void Univers::setParticules(const std::vector<Particule>& ps) {
    particules = ps;
}

void Univers::ajouterParticule(const Particule& p) {
    particules.push_back(p);
}

#pragma endregion

#pragma region METHODES MAINTENANCE UNIVERS

    void Univers::reserver(std::size_t n) { 
        particules.reserve(n);
     }

    void Univers::calculerForces() {
        calc_forces(particules);
    }

    void Univers::avancerPositions(double dt) {
        for (std::size_t i=0; i < particules.size(); ++i) { 
            double m = particules[i].getMasse();
            Vecteur position = particules[i].getPosition();
            Vecteur v = particules[i].getVitesse();
            Vecteur f = particules[i].getForce();

            particules[i].setPosition(position + dt * (v + 0.5  * f * dt / m));
        }
    }

    void Univers::modifierVitesses(double dt, const std::vector<Vecteur>& fOld) {
        for (std::size_t i=0; i < particules.size(); ++i) { 
            double m = particules[i].getMasse();
            Vecteur v = particules[i].getVitesse();
            Vecteur f = particules[i].getForce();

            particules[i].setVitesse(v + dt * 0.5 * (f + fOld[i]) / m);
        }
    }

    void Univers::afficher() const {
        std::ofstream fichier("resultats.txt");
        fichier << std::setprecision(10);

        for (std::size_t i=0; i < particules.size(); ++i) { 
            double x = particules[i].getPosition().getX();
            double y = particules[i].getPosition().getY();
            double z = particules[i].getPosition().getZ();

            std::cout << x << " " << y << " " << z << "\n";
        }
    }

    void Univers::simuler(double dt, double tFin) {
    std::vector<Vecteur> fOld(particules.size());
    calculerForces();

    for (double t = .0; t < tFin; t += dt) {
        afficher();

        avancerPositions(dt);

        for (std::size_t i = 0; i < particules.size(); ++i) {
            fOld[i] = particules[i].getForce();
        }

        calculerForces();
        modifierVitesses(dt, fOld);
    }
}


#pragma endregion