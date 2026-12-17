import java.util.*;

public class Main {
    static long cycles = 0;
    static int[][] tree = {{0,0}, {2,3}, {4,5}, {0,6}, {0,0}, {0,0}, {0,0}};

    static void preorder(int u)  { if (u == 0) return; cycles++; preorder(tree[u][0]); preorder(tree[u][1]); }
    static void inorder(int u)   { if (u == 0) return; cycles++; inorder(tree[u][0]); inorder(tree[u][1]); }
    static void postorder(int u) { if (u == 0) return; cycles++; postorder(tree[u][0]); postorder(tree[u][1]); }

    static int[][] ug = {{1,2}, {0,2}, {0,1,3}, {2}};
    static boolean[] uVis = new boolean[4];
    static boolean cycU(int u, int p) {
        uVis[u] = true;
        for (int v : ug[u]) {
            cycles++;
            if (!uVis[v]) { if (cycU(v, u)) return true; }
            else if (v != p) return true;
        }
        return false;
    }

    static int[][] dg = {{1}, {2}, {0}, {}};
    static int[] state = new int[4];
    static boolean cycD(int u) {
        state[u] = 1;
        for (int v : dg[u]) {
            cycles++;
            if (state[v] == 1) return true;
            if (state[v] == 0 && cycD(v)) return true;
        }
        state[u] = 2;
        return false;
    }

    static int[][] dag = {{2}, {2,3}, {4}, {5}, {5}, {}};
    static boolean[] tVis = new boolean[6];
    static List<Integer> topoOrder = new ArrayList<>();
    static void topo(int u) {
        tVis[u] = true;
        for (int v : dag[u]) {
            cycles++;
            if (!tVis[v]) topo(v);
        }
        topoOrder.add(u);
    }

    static int[][] pg = {{1,2}, {2,3}, {3,4}, {4}, {}};
    static int pathCount = 0;
    static void findPaths(int u, List<Integer> path) {
        if (u == 4) { pathCount++; return; }
        for (int v : pg[u]) {
            cycles++;
            if (!path.contains(v)) {
                path.add(v);
                findPaths(v, path);
                path.remove(path.size() - 1);
            }
        }
    }

    static int[][] grid = {
        {1,1,1,1,1,1,1},
        {1,0,0,0,1,0,1},
        {1,0,1,0,1,0,1},
        {1,0,0,0,0,0,1},
        {1,1,1,0,1,1,1},
        {1,0,0,0,0,0,1},
        {1,1,1,1,1,1,1}
    };
    static void flood(int r, int c) {
        if (r < 0 || r >= 7 || c < 0 || c >= 7 || grid[r][c] != 0) return;
        cycles++;
        grid[r][c] = 2;
        flood(r+1, c); flood(r-1, c); flood(r, c+1); flood(r, c-1);
    }

    public static void main(String[] args) {
        long start = System.nanoTime();

        preorder(1); inorder(1); postorder(1);
        boolean hasU = cycU(0, -1);
        boolean hasD = false;
        for (int i = 0; i < 4; i++) if (state[i] == 0 && cycD(i)) { hasD = true; break; }

        for (int i = 0; i < 6; i++) {
            cycles++;
            if (!tVis[i]) topo(i);
        }
        Collections.reverse(topoOrder);

        List<Integer> path = new ArrayList<>();
        path.add(0);
        findPaths(0, path);
        flood(1, 1);

        long end = System.nanoTime();
        double ms = (end - start) / 1_000_000.0;

        System.out.printf("Futasi ido: %.5f ms%n", ms);
        System.out.println("Ciklusok szama: " + cycles);
        System.out.println("Kor(iranyitatlan/iranyitott): " + hasU + "/" + hasD + ", Utvonalak: " + pathCount);
    }
}
