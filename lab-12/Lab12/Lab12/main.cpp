#include "lab_utils.h"
#include <iostream>
#include <fstream>

void createTestGraphFile(const std::string& filename) {
    std::ofstream file(filename);
    if (file.is_open()) {
        file << "0 1\n";
        file << "0 2\n";
        file << "1 3\n";
        file << "1 4\n";
        file << "2 5\n";
        file << "2 6\n";
        file << "5 6\n";
        file << "5 0\n";
        file.close();
        std::cout << "Utworzono plik testowy: " << filename << std::endl;
    }
}

int main() {
    runListOperations();

    std::cout << "=== ZADANIE: Algorytmy Grafowe ===" << std::endl;

    std::string filename = "graf_dane.txt";
    createTestGraphFile(filename);

    Graph g = readGraphFromFile(filename);

    std::cout << "Wczytano graf o rozmiarze (liczba wezlow): " << g.size() << std::endl;
    for (size_t i = 0; i < g.size(); ++i) {
        if (!g[i].empty()) {
            std::cout << "Wierzcholek " << i << " sasiaduje z: ";
            for (int neighbor : g[i]) std::cout << neighbor << " ";
            std::cout << std::endl;
        }
    }

    runDFS(g, 0);

    return 0;
}