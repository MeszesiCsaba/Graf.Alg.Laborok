#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <iomanip>
using namespace std;

long long cycles = 0;

struct Node { int l, r; };
Node tree[7] = { { 0,0 },{ 2,3 },{ 4,5 },{ 0,6 },{ 0,0 },{ 0,0 },{ 0,0 } };

void preorder(int u) { if (!u) return; cycles++; preorder(tree[u].l); preorder(tree[u].r); }
void inorder(int u) { if (!u) return; cycles++; inorder(tree[u].l); inorder(tree[u].r); }
void postorder(int u) { if (!u) return; cycles++; postorder(tree[u].l); postorder(tree[u].r); }

vector<vector<int>> ug = { { 1,2 },{ 0,2 },{ 0,1,3 },{ 2 } };
bool u_vis[4] = {};
bool cyc_u(int u, int p) {
    u_vis[u] = true;
    for (int v : ug[u]) {
        cycles++;
        if (!u_vis[v]) { if (cyc_u(v, u)) return true; }
        else if (v != p) return true;
    }
    return false;
}

vector<vector<int>> dg = { { 1 },{ 2 },{ 0 },{} };
int state[4] = {};
bool cyc_d(int u) {
    state[u] = 1;
    for (int v : dg[u]) {
        cycles++;
        if (state[v] == 1) return true;
        if (state[v] == 0 && cyc_d(v)) return true;
    }
    state[u] = 2;
    return false;
}

vector<vector<int>> dag = { { 2 },{ 2,3 },{ 4 },{ 5 },{ 5 },{} };
bool t_vis[6] = {};
vector<int> topo_order;
void topo(int u) {
    t_vis[u] = true;
    for (int v : dag[u]) {
        cycles++;
        if (!t_vis[v]) topo(v);
    }
    topo_order.push_back(u);
}

vector<vector<int>> pg = { { 1,2 },{ 2,3 },{ 3,4 },{ 4 },{} };
int path_count = 0;
void find_paths(int u, vector<int>& path) {
    if (u == 4) { path_count++; return; }
    for (int v : pg[u]) {
        cycles++;
        if (find(path.begin(), path.end(), v) == path.end()) {
            path.push_back(v);
            find_paths(v, path);
            path.pop_back();
        }
    }
}

int grid[7][7] = {
    { 1,1,1,1,1,1,1 },
    { 1,0,0,0,1,0,1 },
    { 1,0,1,0,1,0,1 },
    { 1,0,0,0,0,0,1 },
    { 1,1,1,0,1,1,1 },
    { 1,0,0,0,0,0,1 },
    { 1,1,1,1,1,1,1 }
};
void flood(int r, int c) {
    if (r < 0 || r >= 7 || c < 0 || c >= 7 || grid[r][c] != 0) return;
    cycles++;
    grid[r][c] = 2;
    flood(r + 1, c); flood(r - 1, c); flood(r, c + 1); flood(r, c - 1);
}

int main() {
    auto start = chrono::high_resolution_clock::now();

    preorder(1); inorder(1); postorder(1);
    bool has_u = cyc_u(0, -1);
    bool has_d = false;
    for (int i = 0; i < 4; i++) if (state[i] == 0 && cyc_d(i)) { has_d = true; break; }

    for (int i = 0; i < 6; i++) {
        cycles++;
        if (!t_vis[i]) topo(i);
    }
    reverse(topo_order.begin(), topo_order.end());

    vector<int> path = { 0 };
    find_paths(0, path);
    flood(1, 1);

    auto end = chrono::high_resolution_clock::now();
    double ms = chrono::duration<double, milli>(end - start).count();

    cout << fixed << setprecision(5);
    cout << "Futasi ido: " << ms << " ms\n";
    cout << "Ciklusok szama: " << cycles << "\n";
    cout << "Kor(iranyitatlan/iranyitott): " << has_u << "/" << has_d
        << ", Utvonalak: " << path_count << "\n";
    return 0;
}
