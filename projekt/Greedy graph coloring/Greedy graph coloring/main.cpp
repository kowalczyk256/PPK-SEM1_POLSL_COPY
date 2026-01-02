/**
 * @file main.cpp
 * @brief Główny plik źródłowy programu.
 *
 * Plik zawiera funkcję main, która zarządza przepływem sterowania aplikacji.
 * Odpowiada za inicjalizację struktur konfiguracyjnych, wywołanie procesu
 * wczytywania danych oraz uruchomienie algorytmu kolorowania, a także
 * zwraca odpowiednie kody błędów do systemu operacyjnego.
 *
 * @author Paweł Kowalczyk
 * @date 2026
 * @copyright Copyright (c) 2026. Wszelkie prawa zastrzeżone.
 */

#include <iostream>
#include "graph_utils.h"

using namespace std;

int main(int argc, char* argv[]) {
    AppConfig config;

    if (!parseArguments(argc, argv, config)) {
        cout << "Uzycie: " << argv[0] << " -i <plik_wej> -o <plik_wyj>\n";
        return 1;
    }

    Graph graph;

    cout << "Wczytywanie grafu...\n";
    if (!loadGraph(config, graph)) {
        return 2;
    }

    cout << "Wczytano " << graph.vertices.size() << " wierzcholkow.\n";
    cout << "Rozpoczynam kolorowanie...\n";

    runGreedyColoring(config, graph);

    return 0;
}