
#include <iostream>
#include <vector>
#include <chrono>
#include <climits>

using namespace std;
using namespace chrono;

// Bemeneti adatok
int csucsokSzama;
int szinekSzama;
int elekSzama;

vector<int> ar;
vector<vector<int>> szomszedok;
vector<int> szinek;

// Egy algoritmus eredmenyei
struct Eredmeny {
    long long ciklusokSzama = 0;
    long long ervenyesSzinezesek = 0;

    long long minKoltseg = LLONG_MAX;
    long long maxKoltseg = LLONG_MIN;

    vector<int> legolcsobb;
    vector<int> legdragabb;
};

Eredmeny eredmeny;


// Megnezi, hogy az aktualis csucs szinezese ervenyes-e
bool ervenyes(int aktualisCsucs) {

    for (int i = 1; i < aktualisCsucs; i++) {

        if (szomszedok[i][aktualisCsucs] == 1 &&
            szinek[i] == szinek[aktualisCsucs]) {

            return false;
        }
    }

    return true;
}


// Egy teljes szinezes koltsegenek kiszamitasa
long long koltseg() {

    long long osszeg = 0;

    for (int i = 1; i <= csucsokSzama; i++) {
        osszeg += ar[szinek[i]];
    }

    return osszeg;
}


// Egy ervenyes megoldas feldolgozasa
void megoldasFeldolgozasa() {

    eredmeny.ervenyesSzinezesek++;

    long long aktualisKoltseg = koltseg();

    // Legolcsobb szinezes
    if (aktualisKoltseg < eredmeny.minKoltseg) {

        eredmeny.minKoltseg = aktualisKoltseg;
        eredmeny.legolcsobb = szinek;
    }

    // Legdragabb szinezes
    if (aktualisKoltseg > eredmeny.maxKoltseg) {

        eredmeny.maxKoltseg = aktualisKoltseg;
        eredmeny.legdragabb = szinek;
    }
}


// REKURZIV MEGOLDAS
void backRekurziv(int aktualisCsucs) {

    for (int szin = 1; szin <= szinekSzama; szin++) {

        eredmeny.ciklusokSzama++;

        szinek[aktualisCsucs] = szin;

        if (ervenyes(aktualisCsucs)) {

            if (aktualisCsucs == csucsokSzama) {

                megoldasFeldolgozasa();

            }
            else {

                backRekurziv(aktualisCsucs + 1);
            }
        }
    }
}


// ITERATIV MEGOLDAS
void backIterativ() {

    int aktualisCsucs = 1;

    while (aktualisCsucs >= 1) {

        int kovetkezoSzin = szinek[aktualisCsucs] + 1;
        bool talalt = false;

        // Kovetkezo ervenyes szin keresese
        while (kovetkezoSzin <= szinekSzama) {

            eredmeny.ciklusokSzama++;

            szinek[aktualisCsucs] = kovetkezoSzin;

            if (ervenyes(aktualisCsucs)) {

                talalt = true;
                break;
            }

            kovetkezoSzin++;
        }

        if (talalt) {

            if (aktualisCsucs == csucsokSzama) {

                megoldasFeldolgozasa();

            }
            else {

                aktualisCsucs++;

                szinek[aktualisCsucs] = 0;
            }

        }
        else {

            szinek[aktualisCsucs] = 0;

            aktualisCsucs--;
        }
    }
}


// Eredmenyek kiirasa
void eredmenyKiirasa(
    const Eredmeny& adat,
    double futasiIdo,
    string algoritmusNeve
) {

    cout << "\n===== " << algoritmusNeve << " =====\n";

    if (adat.ervenyesSzinezesek == 0) {

        cout << "Nincs ervenyes szinezes!\n";

    }
    else {

        cout << "Legolcsobb szinezes: ";

        for (int i = 1; i <= csucsokSzama; i++) {
            cout << adat.legolcsobb[i] << " ";
        }

        cout << "\nLegkisebb koltseg: "
            << adat.minKoltseg << endl;


        cout << "Legdragabb szinezes: ";

        for (int i = 1; i <= csucsokSzama; i++) {
            cout << adat.legdragabb[i] << " ";
        }

        cout << "\nLegnagyobb koltseg: "
            << adat.maxKoltseg << endl;

        cout << "Ervenyes szinezesek szama: "
            << adat.ervenyesSzinezesek << endl;
    }

    cout << "Ciklusok szama: "
        << adat.ciklusokSzama << endl;

    cout << "Futasi ido: "
        << futasiIdo << " ms" << endl;
}


// Alaphelyzet visszaallitasa
void alaphelyzet() {

    szinek.assign(csucsokSzama + 1, 0);

    eredmeny = Eredmeny();
}


int main() {

    cout << "Csucsok szama: ";
    cin >> csucsokSzama;

    cout << "Szinek szama: ";
    cin >> szinekSzama;

    if (csucsokSzama < 1 || szinekSzama < 1) {
        cout << "Hibas bemenet!" << endl;
        return 1;
    }

    // Szinek arainak beolvasasa
    ar.resize(szinekSzama + 1);

    cout << "\nAdd meg a szinek arat:\n";

    for (int i = 1; i <= szinekSzama; i++) {

        cout << i << ". szin ara: ";
        cin >> ar[i];
    }

    // Szomszedsagi matrix letrehozasa
    szomszedok.assign(
        csucsokSzama + 1,
        vector<int>(csucsokSzama + 1, 0)
    );

    cout << "\nElek szama: ";
    cin >> elekSzama;

    cout << "Add meg az elek vegpontjait:\n";

    for (int i = 0; i < elekSzama; i++) {

        int u, v;

        cin >> u >> v;

        if (u < 1 || u > csucsokSzama ||
            v < 1 || v > csucsokSzama || u == v) {

            cout << "Hibas el!" << endl;
            return 1;
        }

        szomszedok[u][v] = 1;
        szomszedok[v][u] = 1;
    }


    // REKURZIV ALGORITMUS MERÉSE
    alaphelyzet();

    auto kezdes = high_resolution_clock::now();

    backRekurziv(1);

    auto vege = high_resolution_clock::now();

    double rekurzivIdo =
        duration<double, milli>(vege - kezdes).count();

    Eredmeny rekurzivEredmeny = eredmeny;


    // ITERATIV ALGORITMUS MERÉSE
    alaphelyzet();

    kezdes = high_resolution_clock::now();

    backIterativ();

    vege = high_resolution_clock::now();

    double iterativIdo =
        duration<double, milli>(vege - kezdes).count();

    Eredmeny iterativEredmeny = eredmeny;


    // Eredmenyek kiirasa
    eredmenyKiirasa(
        rekurzivEredmeny,
        rekurzivIdo,
        "REKURZIV MEGOLDAS"
    );

    eredmenyKiirasa(
        iterativEredmeny,
        iterativIdo,
        "ITERATIV MEGOLDAS"
    );

    return 0;
}
