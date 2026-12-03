
#include <iostream>
#include <vector>
#include <queue>
#include <chrono>
using namespace std;

const int MAX = 20;

long long ciklusok = 0;

// Egy utvonal adatai
struct Utvonal {
    vector<int> csucsok;
    int koltseg;
};

// Utvonal kiirasa
void kiirUtvonal(vector<int> ut) {
    for (int i = 0; i < ut.size(); i++) {
        cout << ut[i];

        if (i < ut.size() - 1) {
            cout << " -> ";
        }
    }
}

// Megnezi, hogy a csucs mar szerepel-e az utvonalban
bool benneVan(vector<int> ut, int csucs) {
    for (int i = 0; i < ut.size(); i++) {
        ciklusok++;

        if (ut[i] == csucs) {
            return true;
        }
    }

    return false;
}

// a) BFS - IRANYITATLAN GRAF

void bfsIranyitatlan(int n, int graf[MAX][MAX], int start) {

    int latogatva[MAX] = { 0 };
    int sor[MAX];

    int eleje = 1;
    int vege = 1;

    sor[1] = start;
    latogatva[start] = 1;

    cout << "BFS bejaras: ";

    while (eleje <= vege) {
        ciklusok++;

        int aktualis = sor[eleje];
        eleje++;

        cout << aktualis << " ";

        for (int i = 1; i <= n; i++) {
            ciklusok++;

            if (graf[aktualis][i] == 1 && latogatva[i] == 0) {
                vege++;
                sor[vege] = i;
                latogatva[i] = 1;
            }
        }
    }

    cout << endl;
}

// b) BFS - IRANYITOTT GRAF

void bfsIranyitott(int n, int graf[MAX][MAX], int start) {

    int latogatva[MAX] = { 0 };
    int sor[MAX];

    int eleje = 1;
    int vege = 1;

    sor[1] = start;
    latogatva[start] = 1;

    cout << "BFS bejaras: ";

    while (eleje <= vege) {
        ciklusok++;

        int aktualis = sor[eleje];
        eleje++;

        cout << aktualis << " ";

        for (int i = 1; i <= n; i++) {
            ciklusok++;

            if (graf[aktualis][i] == 1 && latogatva[i] == 0) {
                vege++;
                sor[vege] = i;
                latogatva[i] = 1;
            }
        }
    }

    cout << endl;
}

// c) OSSZES UTVONAL KERESESE - IRANYITOTT GRAF

void osszesUtvonal(int n, int graf[MAX][MAX],
    int start, int cel) {

    queue<vector<int>> sor;

    vector<int> kezdo;
    kezdo.push_back(start);

    sor.push(kezdo);

    int darab = 0;

    while (!sor.empty()) {
        ciklusok++;

        vector<int> aktualis = sor.front();
        sor.pop();

        int utolso = aktualis.back();

        if (utolso == cel) {
            kiirUtvonal(aktualis);
            cout << endl;

            darab++;
        }
        else {
            for (int i = 1; i <= n; i++) {
                ciklusok++;

                if (graf[utolso][i] == 1 &&
                    !benneVan(aktualis, i)) {

                    vector<int> uj = aktualis;
                    uj.push_back(i);

                    sor.push(uj);
                }
            }
        }
    }

    cout << "Osszes utvonal: " << darab << endl;
}

// d) LEGOLCSOBB ES LEGDRAGABB UTVONAL
// IRANYITATLAN, SULYOZOTT GRAF

void legjobbUtvonal(int n, int graf[MAX][MAX],
    int start, int cel) {

    queue<Utvonal> sor;

    Utvonal kezdo;
    kezdo.csucsok.push_back(start);
    kezdo.koltseg = 0;

    sor.push(kezdo);

    int minKoltseg = 999999;
    int maxKoltseg = -1;

    vector<int> legolcsobb;
    vector<int> legdragabb;

    while (!sor.empty()) {
        ciklusok++;

        Utvonal aktualis = sor.front();
        sor.pop();

        int utolso = aktualis.csucsok.back();

        if (utolso == cel) {
            if (aktualis.koltseg < minKoltseg) {
                minKoltseg = aktualis.koltseg;
                legolcsobb = aktualis.csucsok;
            }

            if (aktualis.koltseg > maxKoltseg) {
                maxKoltseg = aktualis.koltseg;
                legdragabb = aktualis.csucsok;
            }
        }
        else {
            for (int i = 1; i <= n; i++) {
                ciklusok++;

                if (graf[utolso][i] > 0 &&
                    !benneVan(aktualis.csucsok, i)) {

                    Utvonal uj = aktualis;

                    uj.csucsok.push_back(i);
                    uj.koltseg += graf[utolso][i];

                    sor.push(uj);
                }
            }
        }
    }

    if (minKoltseg == 999999) {
        cout << "Nincs utvonal!" << endl;
    }
    else {
        cout << "Legolcsobb utvonal: ";
        kiirUtvonal(legolcsobb);
        cout << " = " << minKoltseg << endl;

        cout << "Legdragabb utvonal: ";
        kiirUtvonal(legdragabb);
        cout << " = " << maxKoltseg << endl;
    }
}

// e) LEGOLCSOBB ES LEGDRAGABB UTVONAL
// IRANYITOTT, SULYOZOTT GRAF

void legjobbUtvonalIranyitott(int n, int graf[MAX][MAX],
    int start, int cel) {

    queue<Utvonal> sor;

    Utvonal kezdo;
    kezdo.csucsok.push_back(start);
    kezdo.koltseg = 0;

    sor.push(kezdo);

    int minKoltseg = 999999;
    int maxKoltseg = -1;

    vector<int> legolcsobb;
    vector<int> legdragabb;

    while (!sor.empty()) {
        ciklusok++;

        Utvonal aktualis = sor.front();
        sor.pop();

        int utolso = aktualis.csucsok.back();

        if (utolso == cel) {
            if (aktualis.koltseg < minKoltseg) {
                minKoltseg = aktualis.koltseg;
                legolcsobb = aktualis.csucsok;
            }

            if (aktualis.koltseg > maxKoltseg) {
                maxKoltseg = aktualis.koltseg;
                legdragabb = aktualis.csucsok;
            }
        }
        else {
            for (int i = 1; i <= n; i++) {
                ciklusok++;

                if (graf[utolso][i] > 0 &&
                    !benneVan(aktualis.csucsok, i)) {

                    Utvonal uj = aktualis;

                    uj.csucsok.push_back(i);
                    uj.koltseg += graf[utolso][i];

                    sor.push(uj);
                }
            }
        }
    }

    if (minKoltseg == 999999) {
        cout << "Nincs iranyitott utvonal!" << endl;
    }
    else {
        cout << "Legolcsobb utvonal: ";
        kiirUtvonal(legolcsobb);
        cout << " = " << minKoltseg << endl;

        cout << "Legdragabb utvonal: ";
        kiirUtvonal(legdragabb);
        cout << " = " << maxKoltseg << endl;
    }
}

// MAIN

int main() {

    int valasztas;

    cout << "1 - BFS iranyitatlan graf" << endl;
    cout << "2 - BFS iranyitott graf" << endl;
    cout << "3 - Osszes utvonal" << endl;
    cout << "4 - Legolcsobb es legdragabb utvonal (iranyitatlan)" << endl;
    cout << "5 - Legolcsobb es legdragabb utvonal (iranyitott)" << endl;

    cout << "Valasztas: ";
    cin >> valasztas;

    int n, m;

    cout << "Csucsok szama: ";
    cin >> n;

    cout << "Elek szama: ";
    cin >> m;

    if (n < 1 || n >= MAX || m < 0) {
        cout << "Hibas graf meret!" << endl;
        return 0;
    }

    int graf[MAX][MAX] = { 0 };

    int iranyitott = 0;
    int sulyozott = 0;

    if (valasztas == 2 || valasztas == 3 || valasztas == 5) {
        iranyitott = 1;
    }

    if (valasztas == 4 || valasztas == 5) {
        sulyozott = 1;
    }

    if (valasztas < 1 || valasztas > 5) {
        cout << "Hibas valasztas!" << endl;
        return 0;
    }

    cout << "Add meg az elek adatait:" << endl;

    for (int i = 1; i <= m; i++) {
        int a, b, suly = 1;

        cin >> a >> b;

        if (sulyozott == 1) {
            cin >> suly;
        }

        if (a < 1 || a > n || b < 1 || b > n ||
            a == b || suly <= 0) {
            cout << "Hibas eladat!" << endl;
            return 0;
        }

        graf[a][b] = suly;

        if (iranyitott == 0) {
            graf[b][a] = suly;
        }
    }

    int start;

    cout << "Kezdo csucs: ";
    cin >> start;

    if (start < 1 || start > n) {
        cout << "Hibas kezdo csucs!" << endl;
        return 0;
    }

    int cel = 0;

    if (valasztas >= 3) {
        cout << "Cel csucs: ";
        cin >> cel;

        if (cel < 1 || cel > n) {
            cout << "Hibas cel csucs!" << endl;
            return 0;
        }
    }

    ciklusok = 0;

    auto kezdes = chrono::high_resolution_clock::now();

    if (valasztas == 1) {
        bfsIranyitatlan(n, graf, start);
    }
    else if (valasztas == 2) {
        bfsIranyitott(n, graf, start);
    }
    else if (valasztas == 3) {
        osszesUtvonal(n, graf, start, cel);
    }
    else if (valasztas == 4) {
        legjobbUtvonal(n, graf, start, cel);
    }
    else if (valasztas == 5) {
        legjobbUtvonalIranyitott(n, graf, start, cel);
    }

    auto vege = chrono::high_resolution_clock::now();

    chrono::duration<double, milli> ido = vege - kezdes;

    cout << endl;
    cout << "Ciklusok szama: " << ciklusok << endl;
    cout << "Futasi ido: " << ido.count() << " ms" << endl;

    return 0;
}
