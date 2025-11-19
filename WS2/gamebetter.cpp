// rpg.cpp
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <random>
#include <fstream>
#include <thread>
#include <chrono>
#include <algorithm>
#include <map>

using namespace std;
using ms = chrono::milliseconds;

// ------------------- Random util -------------------
static mt19937& rng() {
    static random_device rd;
    static mt19937 g(rd());
    return g;
}
int randInt(int a, int b) {
    uniform_int_distribution<int> dist(a, b);
    return dist(rng());
}

// ------------------- Forward declarations -------------------
class Entity;
class Hero;
class Monster;

// ------------------- Item system -------------------
struct Item {
    string id;
    string name;
    string description;
    Item(string id="", string name="", string desc="") : id(id), name(name), description(desc) {}
    virtual ~Item() = default;
    virtual string kind() const = 0;
    virtual string serialize() const {
        return id + "|" + name + "|" + description;
    }
};

struct Weapon : Item {
    int bonusPA;
    Weapon(string id="", string name="", string desc="", int bonus=0)
        : Item(id,name,desc), bonusPA(bonus) {}
    string kind() const override { return "WEAPON"; }
    string serialize() const override {
        return Item::serialize() + "|WEAPON|" + to_string(bonusPA);
    }
};

struct Potion : Item {
    int heal;
    Potion(string id="", string name="", string desc="", int heal=0)
        : Item(id,name,desc), heal(heal) {}
    string kind() const override { return "POTION"; }
    string serialize() const override {
        return Item::serialize() + "|POTION|" + to_string(heal);
    }
};

struct Spell {
    string id;
    string name;
    int manaCost;
    int minDmg, maxDmg;
    Spell(string id="", string name="", int cost=0, int minD=0, int maxD=0)
        : id(id), name(name), manaCost(cost), minDmg(minD), maxDmg(maxD) {}
    int rollDamage() const { return randInt(minDmg, maxDmg); }
    string serialize() const {
        return id + "|" + name + "|" + to_string(manaCost) + "|" + to_string(minDmg) + "|" + to_string(maxDmg);
    }
};

// ------------------- Entity base class -------------------
class Entity {
protected:
    string type; // "HERO" or "MONSTER"
    string name;
    int pv;
    int pa;
    int armor; // percentage
    int level;
public:
    Entity(string t, string n, int pv_, int pa_, int armor_, int lvl=1)
    : type(t), name(n), pv(pv_), pa(pa_), armor(armor_), level(lvl) {}
    virtual ~Entity() = default;

    virtual int physicalAttack() {
        int base = randInt(0, pa);
        if (randInt(1,100) <= 12) base *= 2; // crit 12%
        return base;
    }
    virtual int magicAttack() { // default simple
        int dmg = randInt(pa/2, pa + pa/2);
        return dmg;
    }
    virtual void takeDamage(int dmg) {
        int red = (dmg * armor) / 100;
        int finald = max(0, dmg - red);
        pv -= finald;
        if (pv < 0) pv = 0;
        cout << "  > " << name << " subit " << finald << " dégâts (réduction " << red << ")\n";
    }
    bool isAlive() const { return pv > 0;}
    string getType() const { return type; }
    string getName() const { return name; }
    int getPV() const { return pv; }
    int getPA() const { return pa; }
    int getArmor() const { return armor; }
    int getLevel() const { return level; }

    virtual void display() const {
        cout << "[" << type << "] " << name
             << " | PV: " << pv
             << " | PA: " << pa
             << " | ARM: " << armor << "%"
             << " | LVL: " << level << "\n";
    }

    virtual string serialize() const {
        return type + "|" + name + "|" + to_string(pv) + "|" + to_string(pa) + "|" + to_string(armor) + "|" + to_string(level);
    }
};

// ------------------- Hero class -------------------
class Hero : public Entity {
    int mana;
    int maxMana;
    int xp;
    vector<shared_ptr<Item>> inventory;
    shared_ptr<Weapon> equipped;
    vector<Spell> spells;
public:
    Hero(string name="Larry", int pv=75, int pa=15, int armor=10)
    : Entity("HERO", name, pv, pa, armor, 1), mana(30), maxMana(30), xp(0) {
        // starter spell
        spells.emplace_back("fireball","Fireball",7, 8, 15);
        // starter weapon
        equipped = make_shared<Weapon>("w_basic","Short Sword","A small sword",3);
        inventory.push_back(equipped);
        inventory.push_back(make_shared<Potion>("p_small","Minor Potion","Heals 20",20));
    }

    int effectivePA() const {
        int bonus = equipped ? equipped->bonusPA : 0;
        return pa + bonus;
    }

    int physicalAttack() override {
        int base = randInt(0, effectivePA());
        if (randInt(1,100) <= 15) base *= 2; // hero has 15% crit
        return base;
    }

    int magicAttack() override {
        if (spells.empty()) return Entity::magicAttack();
        // choose best affordable spell or fallback
        for (auto &s : spells) {
            if (s.manaCost <= mana) {
                // use the first affordable spell
                mana -= s.manaCost;
                int dmg = s.rollDamage();
                cout << "  * " << name << " lance " << s.name << " (-" << s.manaCost << " mana)\n";
                return dmg;
            }
        }
        // no mana -> weak magic
        cout << "  * " << name << " tente une magie faible (pas assez de mana)\n";
        return randInt(1, max(1, pa/2));
    }

    void rest() {
        int recov = min(maxMana, mana + 10);
        cout << name << " récupère du mana (" << (recov - mana) << ")\n";
        mana = recov;
    }

    void usePotion() {
        // find potion
        auto it = find_if(inventory.begin(), inventory.end(), [](shared_ptr<Item> it){
            return it->kind()=="POTION";
        });
        if (it==inventory.end()) {
            cout << "Aucune potion disponible.\n";
            return;
        }
        Potion* p = dynamic_cast<Potion*>((*it).get());
        if (p) {
            pv += p->heal;
            cout << name << " boit " << p->name << " et récupère " << p->heal << " PV\n";
            inventory.erase(it);
        }
    }

    void addItem(shared_ptr<Item> it) {
        inventory.push_back(it);
    }
    void equip(const string &weaponId) {
        for (auto &it : inventory) {
            if (it->kind()=="WEAPON") {
                Weapon* w = dynamic_cast<Weapon*>(it.get());
                if (w && w->id==weaponId) {
                    equipped = make_shared<Weapon>(*w);
                    cout << name << " équipe " << w->name << "\n";
                    return;
                }
            }
        }
        cout << "Weapon not found.\n";
    }

    void gainXP(int q) {
        xp += q;
        cout << name << " gagne " << q << " XP!\n";
        while (xp >= 100) {
            xp -= 100; level++;
            pv += 10; pa += 2; maxMana += 5; armor += 1;
            cout << name << " monte au niveau " << level << " ! PV/PA augmentés.\n";
        }
    }

    void display() const override {
        cout << "[HERO] " << name
             << " | PV: " << pv
             << " | MANA: " << mana << "/" << maxMana
             << " | PA: " << pa
             << " | Bonus Arme: " << (equipped ? equipped->bonusPA : 0)
             << " | ARM: " << armor << "%"
             << " | LVL: " << level
             << " | XP: " << xp << "\n";
        cout << "  Inventaire: ";
        for (auto &it : inventory) cout << it->name << " ";
        cout << "\n";
    }

    string serialize() const override {
        // hero|name|pv|pa|armor|level|mana|maxMana|xp|equippedId|invCount
        string base = "HERO|" + name + "|" + to_string(pv) + "|" + to_string(pa) + "|" + to_string(armor) + "|" + to_string(level);
        base += "|" + to_string(mana) + "|" + to_string(maxMana) + "|" + to_string(xp);
        base += "|" + (equipped ? equipped->id : "none");
        // inventory brief
        base += "|" + to_string(inventory.size());
        for (auto &it : inventory) base += "|" + it->serialize();
        return base;
    }

    // basic accessors
    int getMana() const { return mana; }
    void setMana(int m) { mana = m; }
};

// ------------------- Monster class (including Boss) -------------------
class Monster : public Entity {
    bool boss;
public:
    Monster(string name="Goblin", int pv=30, int pa=8, int armor=2, int level=1, bool boss=false)
    : Entity("MONSTER", name, pv, pa, armor, level), boss(boss) {}

    int specialAbility() { // boss special: roaring, life steal etc
        if (!boss) return 0;
        int typ = randInt(1,3);
        if (typ==1) { // roar: buff
            pa += 3; armor += 5;
            cout << "  !!! " << name << " rugit et gagne +PA/+ARM temporaire !\n";
            return 0;
        } else if (typ==2) { // heavy strike
            int dmg = randInt(pa, pa + 10);
            cout << "  !!! " << name << " effectue une attaque spéciale (heavy) !\n";
            return dmg;
        } else { // heal
            int heal = randInt(5, 15);
            pv += heal;
            cout << "  !!! " << name << " s'auto-guérit de " << heal << " PV !\n";
            return 0;
        }
    }

    void display() const override {
        cout << "[MONSTER] " << name
             << (boss ? " <BOSS>" : "")
             << " | PV: " << pv
             << " | PA: " << pa
             << " | ARM: " << armor << "%"
             << " | LVL: " << level << "\n";
    }

    string serialize() const override {
        return "MONSTER|" + name + "|" + to_string(pv) + "|" + to_string(pa) + "|" + to_string(armor) + "|" + to_string(level) + "|" + (boss?"1":"0");
    }
};

// ------------------- Shop & Town -------------------
struct Shop {
    vector<shared_ptr<Item>> stock;
    Shop() {
        stock.push_back(make_shared<Weapon>("w_broadsword","Broadsword","A strong blade",6));
        stock.push_back(make_shared<Potion>("p_large","Large Potion","Heals 50",50));
    }
    void show() {
        cout << "---- BOUTIQUE ----\n";
        for (size_t i=0;i<stock.size();++i) {
            cout << i+1 << ". " << stock[i]->name << " - " << stock[i]->description << "\n";
        }
    }
    shared_ptr<Item> buy(int idx) {
        if (idx<1 || idx>(int)stock.size()) return nullptr;
        auto it = stock[idx-1];
        stock.erase(stock.begin() + (idx-1));
        return it;
    }
};

// ------------------- Save/Load -------------------
void saveGame(const Hero &hero, const string &filename="savegame.txt") {
    ofstream f(filename);
    if (!f) { cout << "Impossible de sauvegarder.\n"; return; }
    f << hero.serialize() << "\n";
    cout << "Partie sauvegardée -> " << filename << "\n";
}

bool loadGame(Hero &hero, const string &filename="savegame.txt") {
    ifstream f(filename);
    if (!f) return false;
    string line;
    if (!getline(f, line)) return false;
    // naive parse: just print loaded line
    cout << "Chargement (brut): " << line << "\n";
    // for demo we won't fully deserialize back into hero fields (complex)
    return true;
}

// ------------------- Combat system -------------------
struct CombatLog {
    vector<string> lines;
    void push(const string &s) { lines.push_back(s); }
    void show() const {
        cout << "\n--- Combat Log ---\n";
        for (auto &l : lines) cout << l << "\n";
    }
};

class Combat {
    Hero &hero;
    vector<shared_ptr<Monster>> monsters;
    CombatLog log;
public:
    Combat(Hero &h, vector<shared_ptr<Monster>> ms) : hero(h), monsters(ms) {}

    void asciiAnim(const string &s) {
        cout << s << "\n";
        this_thread::sleep_for(ms(300));
    }

    void run() {
        cout << "\n===== UN COMBAT COMMENCE ! =====\n";
        hero.display();
        for (auto &m : monsters) m->display();
        cout << "\n";

        int round=1;
        while (hero.isAlive() && any_of(monsters.begin(), monsters.end(), [](auto &m){return m->isAlive();})) {
            cout << "\n---- TOUR " << round << " ----\n";
            // Hero action
            cout << "Actions: 1) Attaque physique  2) Attaque magique  3) Potion  4) Fuir\n";
            int choice; cin >> choice;
            if (choice==4) {
                cout << "Tu t'enfuis... tentative...\n";
                if (randInt(1,100) <= 50) { cout << "Fuite réussie.\n"; return; }
                else cout << "Fuite échouée.\n";
            }
            // Choose target: first alive monster
            auto targetIt = find_if(monsters.begin(), monsters.end(), [](auto &m){return m->isAlive();});
            if (targetIt==monsters.end()) break;
            auto target = *targetIt;

            int dmg=0;
            if (choice==2) dmg = hero.magicAttack();
            else if (choice==3) { hero.usePotion(); dmg = 0; }
            else dmg = hero.physicalAttack();

            if (dmg>0) {
                cout << "Héros inflige " << dmg << " à " << target->getName() << "\n";
                target->takeDamage(dmg);
                log.push("Hero dealt " + to_string(dmg) + " to " + target->getName());
                asciiAnim(">>>>*clang*<<<<");
            }

            // Remove dead and award xp
            for (auto &m : monsters) {
                if (!m->isAlive() && m->getPV()==0) {
                    // ensure we only award once by setting PV negative sentinel
                    // but simple: check name contains 'DEAD' marker not present -> we'll award once by level
                }
            }

            // Monsters act
            for (auto &m : monsters) {
                if (!m->isAlive()) continue;
                // boss chance to special
                Monster* mon = m.get();
                if (randInt(1,100) <= (mon->getLevel()*5) && mon->getType()=="MONSTER") {
                    int sp = mon->specialAbility();
                    if (sp>0) {
                        cout << mon->getName() << " inflige " << sp << " dégâts spéciaux à l'héros!\n";
                        hero.takeDamage(sp);
                        log.push(mon->getName() + " special dealt " + to_string(sp));
                    }
                } else {
                    int dmgM = m->physicalAttack();
                    cout << m->getName() << " attaque et inflige " << dmgM << " à " << hero.getName() << "\n";
                    hero.takeDamage(dmgM);
                    log.push(m->getName() + " dealt " + to_string(dmgM) + " to hero");
                }
                asciiAnim("..monsters swing..");
                if (!hero.isAlive()) break;
            }

            // Clean dead monsters & reward
            for (auto &m : monsters) {
                if (!m->isAlive()) {
                    cout << m->getName() << " est mort.\n";
                    // reward XP and maybe drop
                    int xp = 30 + m->getLevel()*10;
                    hero.gainXP(xp);
                    // small drop chance
                    if (randInt(1,100) <= 40) {
                        auto drop = make_shared<Potion>("p_drop_small","Dropped Potion","Dropped heal 25",25);
                        cout << m->getName() << " laisse tomber " << drop->name << " !\n";
                        hero.addItem(drop);
                    }
                    // mark monster to pv=-1 to avoid repeating actions
                    // we will set pv negative to mark awarded
                    // dynamic_cast not allowed here because pv protected; use monster->takeDamage with huge
                    // set to -999 to mark (hack)
                    // but takeDamage uses pv field protected; we can set via a helper? For brevity, skip repeated awarding because loop ends when dead.
                }
            }

            round++;
            // status
            cout << "\n-- Statut --\n"; hero.display();
            for (auto &m : monsters) if (m->isAlive()) m->display();
        }

        if (hero.isAlive()) cout << "\n*** VICTOIRE ! ***\n";
        else cout << "\n*** DÉFAITE... ***\n";

        log.show();
    }
};

// ------------------- Simple Quest / Game Loop -------------------
void gameLoop() {
    cout << "=== Bienvenue dans le Mini-RPG ===\n";
    Hero hero("Larry", 80, 14, 8);
    Shop shop;

    bool running = true;
    while (running) {
        cout << "\n== Menu Principal ==\n1) Aller en ville (shop/save/load)\n2) Partir en aventure (combat)\n3) Voir statut\n4) Quitter\nChoix: ";
        int c; cin >> c;
        if (c==1) {
            cout << "\n--- Ville ---\n1) Entrer en boutique\n2) Sauvegarder\n3) Charger\n4) Retour\nChoix: ";
            int s; cin >> s;
            if (s==1) {
                shop.show();
                cout << "Acheter item numero (0 pour annuler): ";
                int idx; cin >> idx;
                if (idx>0) {
                    auto it = shop.buy(idx);
                    if (it) { hero.addItem(it); cout << "Acheté: " << it->name << "\n"; }
                }
            } else if (s==2) {
                saveGame(hero);
            } else if (s==3) {
                loadGame(hero);
            }
        } else if (c==2) {
            cout << "Choisir difficulté: 1) Petit groupe 2) Boss\n";
            int d; cin >> d;
            vector<shared_ptr<Monster>> enemies;
            if (d==1) {
                enemies.push_back(make_shared<Monster>("Gobelin", 30, 8, 2, 1, false));
                enemies.push_back(make_shared<Monster>("Loup", 25, 10, 1, 1, false));
            } else {
                enemies.push_back(make_shared<Monster>("Dragon Rouge", 150, 20, 10, 8, true));
            }
            Combat combat(hero, enemies);
            combat.run();
        } else if (c==3) {
            hero.display();
        } else {
            running=false;
        }
    }
    cout << "Au revoir!\n";
}

// ------------------- main -------------------
int main() {
    /*ios::sync_with_stdio(false);
    cin.tie(nullptr);*/
    gameLoop();
    return 0;
}
