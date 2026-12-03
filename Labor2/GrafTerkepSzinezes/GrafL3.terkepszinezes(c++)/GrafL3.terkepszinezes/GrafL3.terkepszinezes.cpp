
#include <iostream>
#include <chrono>

using namespace std;

const int MAX = 10;

int csucsokSzama = 4;
int szinekSzama = 5;

int szinek[MAX];
int szomszedok[MAX][MAX] = { 0 };

// B alpont: szinek arai
int ar[MAX] = { 0, 10, 20, 30, 40, 50 };

// Legolcsobb es legdragabb megoldas
int minKoltseg = 999999;
int maxKoltseg = 0;

int legolcsobb[MAX];
int legdragabb[MAX];

// Ciklusok szamlalasa
int ciklusokSzama = 0;


// Egy szinezes teljes koltsegenek kiszamitasa
int koltseg() {
    int osszeg = 0;

    for (int i = 1; i <= csucsokSzama; i++) {
        osszeg += ar[szinek[i]];
    }

    return osszeg;
}


// Legolcsobb es legdragabb szinezes frissitese
void legjobbFrissitese() {
    int aktualisKoltseg = koltseg();

    if (aktualisKoltseg < minKoltseg) {
        minKoltseg = aktualisKoltseg;

        for (int i = 1; i <= csucsokSzama; i++) {
            legolcsobb[i] = szinek[i];
        }
    }

    if (aktualisKoltseg > maxKoltseg) {
        maxKoltseg = aktualisKoltseg;

        for (int i = 1; i <= csucsokSzama; i++) {
            legdragabb[i] = szinek[i];
        }
    }
}


// Szomszedos csucsok ellenorzese
bool ervenyes(int aktualisCsucs) {
    for (int i = 1; i <= aktualisCsucs; i++) {
        if (szomszedok[i][aktualisCsucs] == 1 &&
            szinek[i] == szinek[aktualisCsucs]) {
            return false;
        }
    }

    return true;
}


// Visszalepeses algoritmus
void back(int aktualisCsucs) {
    for (int szin = 1; szin <= szinekSzama; szin++) {

        ciklusokSzama++;

        szinek[aktualisCsucs] = szin;

        if (ervenyes(aktualisCsucs)) {

            if (aktualisCsucs == csucsokSzama) {
                legjobbFrissitese();
            }
            else {
                back(aktualisCsucs + 1);
            }
        }
    }
}


// Eredmenyek kiirasa
int main() {

    // Graf elek beallitasa
    szomszedok[1][2] = szomszedok[2][1] = 1;
    szomszedok[1][3] = szomszedok[3][1] = 1;
    szomszedok[1][4] = szomszedok[4][1] = 1;
    szomszedok[3][4] = szomszedok[4][3] = 1;


    // Futasi ido meresenek kezdete
    auto kezdes = chrono::high_resolution_clock::now();

    // Algoritmus inditasa
    back(1);

    // Futasi ido meresenek vege
    auto vege = chrono::high_resolution_clock::now();

    double futasiIdo =
        chrono::duration<double, milli>(vege - kezdes).count();


    // Legolcsobb szinezes
    cout << "Legolcsobb szinezes: ";

    for (int i = 1; i <= csucsokSzama; i++) {
        cout << legolcsobb[i] << " ";
    }

    cout << endl;
    cout << "Legkisebb koltseg: " << minKoltseg << endl;


    // Legdragabb szinezes
    cout << "Legdragabb szinezes: ";

    for (int i = 1; i <= csucsokSzama; i++) {
        cout << legdragabb[i] << " ";
    }

    cout << endl;
    cout << "Legnagyobb koltseg: " << maxKoltseg << endl;


    // Meresi eredmenyek
    cout << "Ciklusok szama: " << ciklusokSzama << endl;
    cout << "Futasi ido: " << futasiIdo << " ms" << endl;

    return 0;
}
