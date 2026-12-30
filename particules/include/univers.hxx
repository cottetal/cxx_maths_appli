#include "particules.hxx"
#include<set>
#include<list>
#include<deque>
#include<vector>
#include<random>
#include<iostream>

class Univers {
    private:
        int dimension;
        std::vector<Particule> particules; 

    public:
        Univers(int dimension = 3,  std::vector<Particule> particules = {}); // constructeur

        int getDimension() const;
        void setDimension(int d);

        std::size_t getNbParticules() const;

        const std::vector<Particule>& getParticules() const;
        void setParticules(const std::vector<Particule>& ps);

        void ajouterParticule(const Particule& p);

        void calculerForces();           // forces d'intéraction
        void avancerPositions(double dt);
        void modifierVitesses(double dt, const std::vector<Vecteur>& fOld);
        void afficher() const;           // positions à l'instant présent

        void simuler(double dt, double tFin); // enchaîne les étapes

    private:
        std::vector<Particule> particules;
};