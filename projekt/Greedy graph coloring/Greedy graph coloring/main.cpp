/**
 * @file main.cpp
 * @brief G³ówny plik programu realizuj¹cego zach³anne kolorowanie grafu.
 *
 * Plik zawiera funkcjê main, która pe³ni rolê zarz¹dcy aplikacji.
 * Odpowiada za sterowanie przep³ywem danych: weryfikuje argumenty startowe,
 * inicjuje puste struktury danych (zbiory wierzcho³ków i krawêdzi) oraz
 * wywo³uje odpowiednie funkcje z modu³u graph_utils w celu przetworzenia danych.
 * 
 * @param argc Liczba argumentów wiersza poleceñ.
 * @param argv Tablica argumentów wiersza poleceñ.
 * @return 0 Pomyœlne zakoñczenie.
 * @return 1 B³¹d parsowania argumentów.
 * @return 2 B³¹d wczytywania grafu.
 * @author Pawe³ Kowalczyk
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