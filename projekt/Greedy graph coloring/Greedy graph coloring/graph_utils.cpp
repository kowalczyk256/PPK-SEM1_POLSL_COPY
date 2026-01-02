/**
 * @file graph_utils.cpp
 * @brief Implementacja logiki biznesowej i algorytmów programu.
 *
 * Plik ten zawiera kod źródłowy funkcji zadeklarowanych w pliku nagłówkowym.
 * Znajduje się tutaj implementacja parsowania argumentów linii poleceń,
 * funkcja wczytująca graf z pliku (z obsługą błędów formatowania) oraz
 * główna logika algorytmu zachłannego kolorowania grafu.
 *
 * @author Paweł Kowalczyk
 * @date 2026
 * @copyright Copyright (c) 2026. Wszelkie prawa zastrzeżone.
 */

#include "graph_utils.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <vector>

using namespace std;

bool areConnected(int u, int v, const unordered_set<pair<int, int>, PairHash>& edges) {
    int first = min(u, v);
    int second = max(u, v);
    return edges.count({ first, second }) > 0;
}

bool parseArguments(int argc, char* argv[], AppConfig& config) {
    for (int i = 1; i < argc - 1; i++) {
        string arg = argv[i];
        if (arg == "-i") {
            config.inputPath = argv[i + 1];
        }
        else if (arg == "-o") {
            config.outputPath = argv[i + 1];
        }
    }

    if (config.inputPath.empty() || config.outputPath.empty()) {
        cerr << "Blad: Nie podano wymaganych przelacznikow -i oraz -o.\n";
        return false;
    }
    return true;
}

bool loadGraph(const AppConfig& config, Graph& graph) {
    ifstream file(config.inputPath);
    if (!file.is_open()) {
        cerr << "Blad: Nie mozna otworzyc pliku: " << config.inputPath << "\n";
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
        graph.vertices.insert(u);
        graph.vertices.insert(v);

        int first = min(u, v);
        int second = max(u, v);
        graph.edges.insert({ first, second });
    }

    return true;
}

void runGreedyColoring(const AppConfig& config, Graph& graph) {
    ofstream file(config.outputPath);
    if (!file.is_open()) {
        cerr << "Blad: Nie mozna utworzyc pliku wyjsciowego: " << config.outputPath << "\n";
        return;
    }

    int currentColor = -1;

    while (!graph.vertices.empty()) {
        vector<int> currentGroup;
        currentColor++;

        vector<int> candidates(graph.vertices.begin(), graph.vertices.end());

        for (int v : candidates) {
            bool conflict = false;

            for (int neighbor : currentGroup) {
                if (areConnected(v, neighbor, graph.edges)) {
                    conflict = true;
                    break;
                }
            }

            if (!conflict) {
                currentGroup.push_back(v);
                graph.vertices.erase(v);
            }
        }

        file << "Kolor " << currentColor << ": ";
        for (int v : currentGroup) {
            file << v << " ";
        }
        file << "\n";
    }

    file.close();
    cout << "Zakonczono. Wynik zapisano w: " << config.outputPath << "\n";
}