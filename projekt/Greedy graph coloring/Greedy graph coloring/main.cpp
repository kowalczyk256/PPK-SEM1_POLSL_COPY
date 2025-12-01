/**
 * @file main.cpp
 * @brief Główny plik programu realizującego zachłanne kolorowanie grafu.
 *
 * Plik zawiera funkcję main, która pełni rolę zarządcy aplikacji.
 * Odpowiada za sterowanie przepływem danych: weryfikuje argumenty startowe,
 * inicjuje puste struktury danych (zbiory wierzchołków i krawędzi) oraz
 * wywołuje odpowiednie funkcje z modułu graph_utils w celu przetworzenia danych.
 * 
 * @param argc Liczba argumentów wiersza poleceń.
 * @param argv Tablica argumentów wiersza poleceń.
 * @return 0 Pomyślne zakończenie.
 * @return 1 Błąd parsowania argumentów.
 * @return 2 Błąd wczytywania grafu.
 * @author Paweł Kowalczyk
 */

#include <iostream>
#include "graph_utils.h"

using namespace std;

int main(int argc, char* argv[]) {
    string inputPath;
    string outputPath;

    if (!parseArguments(argc, argv, inputPath, outputPath)) {
        cout << "Uzycie: " << argv[0] << " -i <plik_wej> -o <plik_wyj>\n";
        return 1;
    }

    VertexSet vertices;
    EdgeSet edges;

    cout << "Wczytywanie grafu z pliku: " << inputPath << "...\n";
    if (!loadGraph(inputPath, vertices, edges)) {
        return 2;
    }

    cout << "Wczytano " << vertices.size() << " wierzcholkow i "
        << edges.size() << " krawedzi.\n";

    saveGraphDebug(outputPath, vertices, edges);

    cout << "Gotowe. Wynik zapisano w: " << outputPath << "\n";

    return 0;
}