package com.mycompany;

public class GrafL02Terkepszinezes {
    static final int MAX = 10;

    static int csucsokSzama = 4;
    static int szinekSzama = 5;

    static int[] szinek = new int[MAX];
    static int[][] szomszedok = new int[MAX][MAX];

    // B alpont: szinek arai
    static int[] ar = {0, 10, 20, 30, 40, 50};

    // Legolcsobb es legdragabb megoldas
    static int minKoltseg = 999999;
    static int maxKoltseg = 0;

    static int[] legolcsobb = new int[MAX];
    static int[] legdragabb = new int[MAX];

    // Ciklusok szamlalasa
    static int ciklusokSzama = 0;


    // Egy szinezes teljes koltsegenek kiszamitasa
    static int koltseg() {
        int osszeg = 0;

        for (int i = 1; i <= csucsokSzama; i++) {
            osszeg += ar[szinek[i]];
        }

        return osszeg;
    }


    // Legolcsobb es legdragabb szinezes frissitese
    static void legjobbFrissitese() {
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
    static boolean ervenyes(int aktualisCsucs) {
        for (int i = 1; i <= aktualisCsucs; i++) {

            if (szomszedok[i][aktualisCsucs] == 1
                    && szinek[i] == szinek[aktualisCsucs]) {
                return false;
            }
        }

        return true;
    }


    // Visszalepeses algoritmus
    static void back(int aktualisCsucs) {

        for (int szin = 1; szin <= szinekSzama; szin++) {

            ciklusokSzama++;

            szinek[aktualisCsucs] = szin;

            if (ervenyes(aktualisCsucs)) {

                if (aktualisCsucs == csucsokSzama) {
                    legjobbFrissitese();
                } else {
                    back(aktualisCsucs + 1);
                }
            }
        }
    }


    public static void main(String[] args) {

        // Graf elek beallitasa
        szomszedok[1][2] = szomszedok[2][1] = 1;
        szomszedok[1][3] = szomszedok[3][1] = 1;
        szomszedok[1][4] = szomszedok[4][1] = 1;
        szomszedok[3][4] = szomszedok[4][3] = 1;


        // Futasi ido meresenek kezdete
        long kezdes = System.nanoTime();

        // Algoritmus inditasa
        back(1);

        // Futasi ido meresenek vege
        long vege = System.nanoTime();

        double futasiIdo = (vege - kezdes) / 1_000_000.0;


        // Legolcsobb szinezes
        System.out.print("Legolcsobb szinezes: ");

        for (int i = 1; i <= csucsokSzama; i++) {
            System.out.print(legolcsobb[i] + " ");
        }

        System.out.println();
        System.out.println("Legkisebb koltseg: " + minKoltseg);


        // Legdragabb szinezes
        System.out.print("Legdragabb szinezes: ");

        for (int i = 1; i <= csucsokSzama; i++) {
            System.out.print(legdragabb[i] + " ");
        }

        System.out.println();
        System.out.println("Legnagyobb koltseg: " + maxKoltseg);


        // Meresi eredmenyek
        System.out.println("Ciklusok szama: " + ciklusokSzama);
        System.out.println("Futasi ido: " + futasiIdo + " ms");
    }
}
