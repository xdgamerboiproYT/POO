#include <iostream>
#include <string>
using namespace std;

// --------- Question a ---------
class Vehicule {
private:
    int max_speed;
    int mileage;

public:
    Vehicule() {
        max_speed = 240;
        mileage = 0;
    }

    void setmax_speed(int speed) {
        if (speed < 200)
            max_speed = 240;
        else
            max_speed = speed;
    }

    int getmax_speed() const {
        return max_speed;
    }

    void setmileage(int m) {
        if (m < 0)
            mileage = 0;
        else
            mileage = m;
    }

    int getmileage() const {
        return mileage;
    }
};


class Bus : public Vehicule {
private:
    int seat_capacity;

public:
    Bus() {
        seat_capacity = 10;
    }

    void setseating_capacity(int seats) {
        if (seats < 10 || seats > 50)
            seat_capacity = 50;
        else
            seat_capacity = seats;
    }

    int getseating_capacity() const {
        return seat_capacity;
    }

    void get_info() const {
        cout << "Il s'agit d'un bus d'une capacité de "
             << seat_capacity << " places, avec une vitesse maximale de "
             << getmax_speed() << " kmh et son kilométrage est de "
             << getmileage() << " km." << endl;
    }
};



class SchoolBus : public Bus {

    private:

        std::string school_name;

    public:

// Constructeur

SchoolBus(std::string sn) {

school_name = sn;

}

// Getter pour school_name

std::string getSchoolName() {

return school_name;

}

// Setter pour school_name

void setSchoolName(std::string sn) {

school_name = sn;

}

static int countbigbus(SchoolBus t[],int n) {
    int count = 0;

    for (int i = 0; i < n; i++) {
        if (t[i].getseating_capacity() >= 40 && t[i].getmileage() < 200000) {
            count++;
        }
    }

    return count;
}

//type your code here
};


int main() {
    // Création d'un bus classique
    Bus b1;
    b1.setseating_capacity(30);
    b1.setmax_speed(180);
    b1.setmileage(50000);
    b1.get_info();  // Affiche les infos du bus

    // Création de quelques SchoolBus
    SchoolBus s1("École Primaire");
    s1.setseating_capacity(45);
    s1.setmax_speed(150);
    s1.setmileage(100000);

    SchoolBus s2("Lycée Central");
    s2.setseating_capacity(35);
    s2.setmax_speed(160);
    s2.setmileage(250000);

    SchoolBus s3("Collège Nord");
    s3.setseating_capacity(50);
    s3.setmax_speed(170);
    s3.setmileage(180000);

    // Tableau de SchoolBus
    SchoolBus buses[] = {s1, s2, s3};

    // Compter les grands bus (≥ 40 places et < 200000 km)
    int bigCount = SchoolBus::countbigbus(buses, 3);
    cout << "Nombre de grands bus avec moins de 200000 km : " << bigCount << endl;

    // Afficher le nom d'une école
    cout << "Le premier bus scolaire appartient à : " << s1.getSchoolName() << endl;

    return 0;
}
