
import java.util.*;

public class GrafLab2 {

    static long ciklusok = 0;

    // Egy utvonal adatai
    static class Utvonal {
        ArrayList<Integer> csucsok;
        int koltseg;

        Utvonal(ArrayList<Integer> csucsok, int koltseg) {
            this.csucsok = csucsok;
            this.koltseg = koltseg;
        }
    }

    // Megnezi, hogy a csucs szerepel-e mar az utvonalban
    static boolean benneVan(ArrayList<Integer> ut, int csucs) {
        for (int i = 0; i < ut.size(); i++) {
            ciklusok++;

            if (ut.get(i) == csucs) {
                return true;
            }
        }

        return false;
    }

    // Utvonal kiirasa
    static void kiirUtvonal(ArrayList<Integer> ut) {
        for (int i = 0; i < ut.size(); i++) {
            System.out.print(ut.get(i));

            if (i < ut.size() - 1) {
                System.out.print(" -> ");
            }
        }

        System.out.println();
    }

    // Legolcsobb es legdragabb utvonal keresese
    static void legjobbUtvonal(int n, int[][] graf, int start, int cel) {

        Queue<Utvonal> sor = new LinkedList<>();

        ArrayList<Integer> kezdo = new ArrayList<>();
        kezdo.add(start);

        sor.add(new Utvonal(kezdo, 0));

        int minKoltseg = Integer.MAX_VALUE;
        int maxKoltseg = -1;

        ArrayList<Integer> legolcsobb = new ArrayList<>();
        ArrayList<Integer> legdragabb = new ArrayList<>();

        while (!sor.isEmpty()) {
            ciklusok++;

            Utvonal aktualis = sor.poll();

            int utolso = aktualis.csucsok.get(
                aktualis.csucsok.size() - 1
            );

            if (utolso == cel) {

                if (aktualis.koltseg < minKoltseg) {
                    minKoltseg = aktualis.koltseg;
                    legolcsobb = new ArrayList<>(aktualis.csucsok);
                }

                if (aktualis.koltseg > maxKoltseg) {
                    maxKoltseg = aktualis.koltseg;
                    legdragabb = new ArrayList<>(aktualis.csucsok);
                }

            } else {

                for (int i = 1; i <= n; i++) {
                    ciklusok++;

                    if (graf[utolso][i] > 0 &&
                        !benneVan(aktualis.csucsok, i)) {

                        ArrayList<Integer> uj =
                            new ArrayList<>(aktualis.csucsok);

                        uj.add(i);

                        int ujKoltseg =
                            aktualis.koltseg + graf[utolso][i];

                        sor.add(new Utvonal(uj, ujKoltseg));
                    }
                }
            }
        }

        if (minKoltseg == Integer.MAX_VALUE) {
            System.out.println("Nincs iranyitott utvonal!");
        } else {

            System.out.print("Legolcsobb utvonal: ");
            kiirUtvonal(legolcsobb);
            System.out.println("Koltseg: " + minKoltseg);

            System.out.print("Legdragabb utvonal: ");
            kiirUtvonal(legdragabb);
            System.out.println("Koltseg: " + maxKoltseg);
        }
    }

    // MAIN
    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        System.out.println("IRANYITOTT, SULYOZOTT GRAF");

        System.out.print("Csucsok szama: ");
        int n = sc.nextInt();

        System.out.print("Elek szama: ");
        int m = sc.nextInt();

        int[][] graf = new int[n + 1][n + 1];

        System.out.println("Add meg az elek adatait:");

        for (int i = 0; i < m; i++) {
            int a = sc.nextInt();
            int b = sc.nextInt();
            int suly = sc.nextInt();

            graf[a][b] = suly;
        }

        System.out.print("Kezdo csucs: ");
        int start = sc.nextInt();

        System.out.print("Cel csucs: ");
        int cel = sc.nextInt();

        ciklusok = 0;

        long kezdes = System.nanoTime();

        legjobbUtvonal(n, graf, start, cel);

        long vege = System.nanoTime();

        double ido = (vege - kezdes) / 1_000_000.0;

        System.out.println("Ciklusok szama: " + ciklusok);
        System.out.println("Futasi ido: " + ido + " ms");

        sc.close();
    }
}
