//Paweł Kowalczyk © 2026

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

void przeszukiwanie_wszerz(const vector<vector<int>>& graf, int s) {
    int n = graf.size();

    vector<bool> odwiedzone(n, false);

    queue<int> Q;

    odwiedzone[s] = true;
    Q.push(s);

    cout << "Przebieg algorytmu BFS: ";

    while (!Q.empty()) {
        int u = Q.front();
        Q.pop();

        cout << u << " ";

        for (int v : graf[u]) {
            if (odwiedzone[v] == false) {
                odwiedzone[v] = true;
                Q.push(v);
            }
        }
    }
    cout << endl;
}

int main() {
    int liczba_wierzcholkow = 6;
    vector<vector<int>> graf(liczba_wierzcholkow);

    graf[0] = { 1, 2 };
    graf[1] = { 0, 3, 4 };
    graf[2] = { 0, 5 };
    graf[3] = { 1 };
    graf[4] = { 1 };
    graf[5] = { 2 };

    cout << "Rozpoczynam przeszukiwanie dla wierzcholka 0:" << endl;
    przeszukiwanie_wszerz(graf, 0);

    return 0;
}