#include "vecteur.hxx"
#include<set>
#include<list>
#include<deque>
#include<vector>
#include<random>
#include<iostream>

class Particule {
    private:
        Vecteur position; // position de la particule dans l'espace
        Vecteur vitesse; // vitesse de la particule dans l'espace
        double masse; // masse de la particule
        int id; // identifiant de la particule
        int categorie; // catégorie de la particule
        Vecteur force; // force appliquée sur la particule

    public:
        Particule(double masse = 0.0,
            Vecteur position = Vecteur(0.0, 0.0, 0.0),
            Vecteur vitesse = Vecteur(0.0, 0.0, 0.0),
            int id = 0, 
            int categorie = 0, 
            Vecteur force = Vecteur(0.0, 0.0, 0.0)); // constructeur

        double getMasse() const; // accesseur (”getter”)
        void setMasse(double m); // mutateur (”setter”)

        Vecteur getPosition() const;
        void setPosition(Vecteur p);

        Vecteur getVitesse() const;
        void setVitesse(Vecteur v);

        int getID() const;
        void setID(int i);

        int getCategorie() const;
        void setCategorie(int c);

        Vecteur getForce() const;
        void setForce(Vecteur f);
};

void calc_forces(std::vector<Particule>& ps); // calcul des forces d'interaction entre les particules

void stromer_verlet(std::vector<Particule>& ps, double dt, double tend); // evolution d'un ensemble de particules dans le temps