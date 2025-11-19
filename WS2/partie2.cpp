#include <iostream>
using namespace std;
class Creature {
public:
 Creature() {} // Constructeur par défaut sans paramètre
 Creature(const Creature &c) {
 // Constructeur par copie
 cout << "A creature has been duplicated" << endl;
 }
 ~Creature() {
 // Destructeur
 cout << "A Creature has been destroyed" << endl;
 }
};




/*void foo(Creature c) {
 cout << "foo" << endl;
}
int main(int argc, char const *argv[])
{
 Creature ogre;
 Creature shrek = ogre;
 cout << "before foo" << endl;
 foo(shrek);
 cout << "after foo" << endl;
 return 0;
}*/

/*void foo(Creature &c) {
 cout << "foo" << endl;
 Creature a = c;
}
int main(int argc, char const *argv[])
{
 Creature ogre;
 cout << "before foo" << endl;
 foo(ogre);
 cout << "after foo" << endl;
 return 0;
}*/

/*void bar(Creature* c) {
 cout << "bar" << endl;
 delete c;
}
int main(int argc, char const *argv[])
{
 Creature ogre;
 Creature *shrek = new Creature(ogre);
 cout << "before bar" << endl;
 bar(shrek);
 cout << "after bar" << endl;
 return 0;
}*/


Creature foo(Creature &c) {
 cout << "foo" << endl;
 Creature local = c;
 return c;
}
int main(int argc, char const *argv[])
{
 Creature ogre;
 cout << "before foo" << endl;
 Creature shrek = foo(ogre);
 cout << "after foo" << endl;
 return 0;
}

/*copier par valeur et convenients simple a comprendre et ne modifie pas l'originel ducoup independance entre la copie et originel
donc on peut faire ce que on veut avec la copie
inconvenients parce que ça peut etre couteuese si on copie une grosse classe, on peut pas modifier l'originel, et ça declenche les
instruction de construire et detruire l'objet*/

/*passage par reference est convenients comme c'est moin couteuse et rapide comme pas de copie et ça modifie l'original
pas besoin de utliser des pointeurs
inconvenients comme c'est capable de faire des effets de bords on voit pas que on modifie la vraie valeur aussi on peut
pas utiliser des conditions "pas d'objet" comme une reference refere toujours a une objet valable*/
