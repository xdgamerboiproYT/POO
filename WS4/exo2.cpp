#include <iostream>
#include <string>
using namespace std;

class Room {
protected:
    int nb_windows;
    string color;

public:
    Room(int nb_windows, string color) : nb_windows(nb_windows), color(color) {}
    virtual ~Room() {} // nécessaire pour dynamic_cast

    int getNbWindows() { return nb_windows; }
    void setNbWindows(int nb) { nb_windows = nb; }

    string getColor() { return color; }
    void setColor(string c) { color = c; }
};

class Bathroom : public Room {
    bool has_Shower;

public:
    Bathroom(int nb_windows, string color, bool has_Shower)
        : Room(nb_windows, color), has_Shower(has_Shower) {}

    bool getHasShower() { return has_Shower; }
    void setHasShower(bool h) { has_Shower = h; }
};

class Bedroom : public Room {
    int nb_beds;

public:
    Bedroom(int nb_windows, string color, int nb_beds)
        : Room(nb_windows, color), nb_beds(nb_beds) {}

    int getNbBeds() { return nb_beds; }
    void setNbBeds(int n) { nb_beds = n; }
};

class House {
    Room** rooms;
    int nbRooms;

public:
    House(int nbRooms) : nbRooms(nbRooms) {
        rooms = new Room*[nbRooms]();
    }
    ~House() { delete[] rooms; }

    void setRoom(int i, Room* r) { rooms[i] = r; }

    void getNbOfBathroom() {
        int c = 0;
        for(int i=0;i<nbRooms;i++) if(dynamic_cast<Bathroom*>(rooms[i])) c++;
        cout << "Salles de bain: " << c << endl;
    }

    void getNbOfBedroom() {
        int c = 0;
        for(int i=0;i<nbRooms;i++) if(dynamic_cast<Bedroom*>(rooms[i])) c++;
        cout << "Chambres: " << c << endl;
    }
};

int main() {
    House h(3);
    h.setRoom(0, new Bathroom(1,"blanc",true));
    h.setRoom(1, new Bedroom(2,"bleu",2));
    h.setRoom(2, new Room(1,"rouge"));

    h.getNbOfBathroom();
    h.getNbOfBedroom();
}
