/**
 * @file graph_utils.cpp
 * @brief Implementacja funkcji pomocniczych do obs³ugi grafu i plików.
 *
 * Plik ten zawiera definicje funkcji zadeklarowanych w pliku nag³ówkowym graph_utils.h.
 * Znajduje siê tutaj szczegó³owa logika parsowania argumentów wiersza poleceñ,
 * algorytm "czyszczenia" i wczytywania danych z pliku wejœciowego oraz funkcje
 * testowe do zapisu wyników.
 *
 * @author Pawe³ Kowalczyk
 */

#include "graph_utils.h"
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

bool parseArguments(int argc, char* argv[], string& inputPath, string& outputPath) {
    for (int i = 1; i < argc - 1; i++) {
        string arg = argv[i];
        if (arg == "-i") {
            inputPath = argv[i + 1];
        }
        else if (arg == "-o") {
            outputPath = argv[i + 1];
        }
    }

    if (inputPath.empty() || outputPath.empty()) {
        cerr << "Blad: Nie podano wymaganych przelacznikow -i oraz -o.\n";
        return false;
    }
    return true;
}

bool loadGraph(const string& filename, VertexSet& vertices, EdgeSet& edges) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Blad: Nie mozna otworzyc pliku wejsciowego: " << filename << "\n";
        return false;
    }

    string content, line;
    while (getline(file, line)) {
        for (char& c : line) {
            if (!isdigit(c)) {
                c = ' ';
            }
        }
        content += line + " ";
    }
    file.close();

    stringstream ss(content);
    int u, v;

    while (ss >> u >> v) {
        vertices.insert(u);
        vertices.insert(v);

        int first = min(u, v);
        int second = max(u, v);

        edges.insert({ first, second });
    }

    return true;
}

void saveGraphDebug(const string& filename, const VertexSet& vertices, const EdgeSet& edges) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Blad: Nie mozna utworzyc pliku wyjsciowego: " << filename << "\n";
        return;
    }

    file << "Znalezione wierzcholki (niepokolorowane):\n";
    for (int v : vertices) {
        file << v << " ";
    }
    file << "\n\n";

    file << "Znalezione krawedzie (format: mniejszy wiekszy):\n";
    for (const auto& edge : edges) {
        file << "(" << edge.first << ", " << edge.second << ")\n";
    }

    file.close();
}