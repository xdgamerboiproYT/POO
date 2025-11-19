#include <iostream>
#include <string>
#include <random>
using namespace std;

class Heros {
private:
    string nom{"Larry"};
    int pv{1};
    int pa{1};

public:
    Heros() {}

    Heros(string nom, int pv, int pa) : nom(nom), pv(pv), pa(pa) {}

    void affichage() {
        cout << "Voici: " << nom
             << " le Puissant, avec PV: " << pv
             << " et PA: " << pa << endl;
    }

    int attaque() {
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> distrib(0, pa);
        return distrib(gen);
    }

    void subitDegat(int degat) {
        pv -= degat;
    }

    bool estVivant() {
        return pv > 0;
    }
};


class Creature {
private:
    int pv{1};
    int pa{1};
    int niveau{1};

public:
    Creature() {}

    Creature(int pv, int pa, int niveau) : pv(pv), pa(pa), niveau(niveau) {}

    void affichage() {
        cout << "Voici la créature méchante, PV: " << pv
             << ", PA: " << pa
             << ", Niveau: " << niveau << endl;
    }

    int attaque() {
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> distrib(0, pa);
        return distrib(gen);
    }

    void subitDegat(int degat) {
        pv -= degat;
    }

    bool estVivant() {
        return pv > 0;
    }
};


int main() {
    Heros h("Larry", 75, 10);
    Creature c(100, 5, 5);

    h.affichage();
    c.affichage();

    int Degath=h.attaque();
    cout<< "le heros inflige : "<< Degath << " Degats" << endl;

    return 0;
}
