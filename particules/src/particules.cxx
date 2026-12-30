#include "particules.hxx"
#include<fstream>
#include<iomanip>

#pragma region CONSTRUCTEUR

Particule::Particule(double masse, Vecteur position,
                     Vecteur vitesse, int id,
                     int categorie, Vecteur force)
    : position(position),
      vitesse(vitesse),
      masse(masse),
      id(id),
      categorie(categorie),
      force(force)
{
}

#pragma endregion

#pragma region METHODES GET SET

double Particule::getMasse() const {
    return masse;
}

void Particule::setMasse(double m) {
    masse = m;
}

Vecteur Particule::getPosition() const {
    return position;
}

void Particule::setPosition(Vecteur p) {
    position = p;
}

Vecteur Particule::getVitesse() const {
    return vitesse;
}
void Particule::setVitesse(Vecteur v) {
    vitesse = v;
}

int Particule::getID() const {
    return id;
}
void Particule::setID(int i) {
    id = i;
}

int Particule::getCategorie() const {
    return categorie;
}
void Particule::setCategorie(int c) {
    categorie = c;
}

Vecteur Particule::getForce() const {
    return force;
}
void Particule::setForce(Vecteur f) {
    force = f;
}

#pragma endregion

void calc_forces(std::vector<Particule>& ps) {
    for (std::size_t i=0; i < ps.size(); ++i) {
        ps[i].setForce(Vecteur());
    }
    for (std::size_t i=0; i < ps.size(); ++i) {
        for (std::size_t j=i+1; j < ps.size(); ++j) {
            double mi = ps[i].getMasse();
            double mj = ps[j].getMasse();
            Vecteur position_i = ps[i].getPosition();
            Vecteur position_j = ps[j].getPosition();
            double rij = (position_i - position_j).getNorme();
            Vecteur fi = ps[i].getForce();
            Vecteur fj = ps[j].getForce();


            ps[i].setForce(fi + mi*mj*(position_j - position_i) / (rij*rij*rij));
            ps[j].setForce(fj + mi*mj*(position_i - position_j) / (rij*rij*rij));
        }
    }
}

void stromer_verlet(std::vector<Particule>& ps, double dt, double tend) {
    std::vector<Vecteur> fo;
    fo.resize(ps.size());

    calc_forces(ps);

    std::ofstream fichier("resultats.txt");
    fichier << std::setprecision(10);

    for (double t = dt ; t < tend; t = t + dt) {
        for (std::size_t i=0; i < ps.size(); ++i) { 
            double m = ps[i].getMasse();
            Vecteur position_i = ps[i].getPosition();
            Vecteur vi = ps[i].getVitesse();
            Vecteur fi = ps[i].getForce();

            ps[i].setPosition(position_i + dt * (vi + 0.5 * fi * dt / m));

            fo[i] = fi;
        }
    
        calc_forces(ps);

        for (std::size_t i=0; i < ps.size(); ++i) { 
            double mi = ps[i].getMasse();
            Vecteur vi = ps[i].getVitesse();
            Vecteur fi = ps[i].getForce();
            Vecteur foi = fo[i];

            ps[i].setVitesse(vi + dt * 0.5 * (fi + foi) / mi);
        }
        
        std::cout << "t = " << t << "\n";
        fichier << t << " ";

        double ec = 0.0;
        double ep = 0.0;

        for (std::size_t i=0; i < ps.size(); ++i) {  
            double mi = ps[i].getMasse();
            Vecteur position_i = ps[i].getPosition();
            Vecteur vi = ps[i].getVitesse();

            ec += 0.5 * mi * vi.dot(vi);
            for (std::size_t j=i+1; j < ps.size(); ++j) {
                Vecteur positionj = ps[j].getPosition();
                double rij = (position_i - positionj).getNorme();
                ep -= mi * ps[j].getMasse() / rij;
            }

            double x = position_i.getX(), y = position_i.getY(), z = position_i.getZ();

            fichier << x << " " << y << " " << z << " ";
            std::cout << "Particule " << i << ": x = " << x << ", y = " << y << ", z = " << z << "\n";
        }

        double e = ec + ep;
        std::cout << "ENERGIE = " << e << "\n";

        fichier << "\n";
    }
}