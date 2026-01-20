#include "lab_utils.h"
#include <algorithm>
#include <fstream>
#include <iostream>

void printList(const std::list<int>& l, const std::string& msg) {
    if (!msg.empty()) {
        std::cout << msg << ": ";
    }
    for (const int& val : l) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
}

void runListOperations() {
    std::cout << "=== ZADANIE: std::list ===" << std::endl;

    std::list<int> myList;

    for (int i = 0; i < 100; ++i) {
        myList.push_back(i);
    }

    for (int i = -1; i >= -100; --i) {
        myList.push_front(i);
    }

    printList(myList, "3. Lista po wypelnieniu");

    auto it125 = std::find(myList.begin(), myList.end(), 125);
    if (it125 != myList.end()) {
        std::cout << "Znaleziono element 125." << std::endl;
    }
    else {
        std::cout << "Nie znaleziono elementu 125." << std::endl;
    }

    auto itStart = std::find(myList.begin(), myList.end(), -40);
    auto itEnd = std::find(myList.begin(), myList.end(), 41);

    if (itStart != myList.end() && itEnd != myList.end()) {
        myList.erase(itStart, itEnd);
        std::cout << "Usunieto zakres od -40 do elementu przed 41." << std::endl;
    }

    printList(myList, "4. Lista po usunieciu zakresu");

    auto it80 = std::find(myList.begin(), myList.end(), 80);
    if (it80 != myList.end()) {
        myList.insert(it80, -1);
        std::cout << "Wstawiono -1 przed 80." << std::endl;
    }

    printList(myList, "5. Lista po wstawieniu -1");

    for (int i = 0; i < 3; ++i) if (!myList.empty()) myList.pop_back();
    for (int i = 0; i < 5; ++i) if (!myList.empty()) myList.pop_front();
    std::cout << "Usunieto 3 ostatnie i 5 pierwszych elementow." << std::endl;

    myList.sort();

    printList(myList, "7. Posortowana rosnaco");

    myList.sort(std::greater<int>());

    printList(myList, "7. Posortowana malejaco");

    std::cout << std::endl;
}

void dfs_visit(int u, std::vector<bool>& visited, const Graph& graph) {
    visited[u] = true;
    std::cout << u << " ";

    for (int v : graph[u]) {
        if (!visited[v]) {
            dfs_visit(v, visited, graph);
        }
    }
}

Graph readGraphFromFile(const std::string& filename) {
    std::ifstream file(filename);
    Graph graph;

    if (!file.is_open()) {
        std::cerr << "Blad: Nie mozna otworzyc pliku " << filename << std::endl;
        return graph;
    }

    int u, v;
    while (file >> u >> v) {
        int max_idx = std::max(u, v);
        if (max_idx >= graph.size()) {
            graph.resize(max_idx + 1);
        }

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    file.close();
    return graph;
}

void runDFS(const Graph& graph, int startNode) {
    if (graph.empty()) {
        std::cout << "Graf jest pusty!" << std::endl;
        return;
    }

    if (startNode < 0 || startNode >= graph.size()) {
        std::cout << "Wezel startowy poza zakresem!" << std::endl;
        return;
    }

    std::vector<bool> visited(graph.size(), false);

    std::cout << "DFS startujac od wezla " << startNode << ": ";

    dfs_visit(startNode, visited, graph);

    std::cout << std::endl;
}