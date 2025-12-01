/**
 * @file graph_utils.h
 * @brief Plik nagłówkowy zawierający deklaracje struktur danych i funkcji pomocniczych.
 *
 * Plik ten definiuje niezbędne typy danych do reprezentacji grafu (zbiory wierzchołów
 * i krawędzi) oraz zapowiada funkcje odpowiedzialne za obsługę wejścia/wyjścia,
 * w tym parsowanie argumentów linii poleceń i wczytywanie pliku z danymi.
 *
 * @author Paweł Kowalczyk
 */

#ifndef GRAPH_UTILS_H
#define GRAPH_UTILS_H

#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <utility>
#include <functional>

using namespace std;

 /**
 * @struct PairHash
 * @brief Prosta struktura haszująca dla par liczb.
 * * Potrzebna, aby używać pair w unordered_set.
 * Zamienia pary liczb na jeden unikalny numer.
 */
struct PairHash {
    size_t operator()(const pair<int, int>& p) const {
        return p.first * 100000 + p.second;
    }
};

/**
 * @typedef VertexSet
 * @brief Alias dla typu zbioru wierzchołków.
 *
 * Używamy unordered_set<int>, aby przechowywać unikalne numery wierzchołków.
 * Zbiór ten automatycznie ignoruje duplikaty i zapewnia szybki dostęp.
 */
using VertexSet = unordered_set<int>;

/**
 * @typedef EdgeSet
 * @brief Alias dla typu zbioru krawędzi.
 *
 * Używamy unordered_set z naszą własną strukturą haszującą PairHash.
 * Przechowuje pary wierzchołków (u, v) reprezentujące krawędzie.
 */
using EdgeSet = unordered_set<pair<int, int>, PairHash>;

/**
 * @brief Parsuje argumenty przekazane z wiersza poleceń.
 *
 * Funkcja analizuje tablicę argv w poszukiwaniu przełączników:
 * -i (ścieżka wejściowa)
 * -o (ścieżka wyjściowa)
 *
 * @param argc Liczba argumentów (przekazana z funkcji main).
 * @param argv Tablica wskaźników na argumenty (przekazana z funkcji main).
 * @param inputPath Referencja do stringa, gdzie zostanie zapisana ścieżka pliku wejściowego.
 * @param outputPath Referencja do stringa, gdzie zostanie zapisana ścieżka pliku wyjściowego.
 * @return true Jeśli znaleziono oba wymagane przełączniki i ich wartości.
 * @return false Jeśli brakuje argumentów lub są one niepoprawne.
 */
bool parseArguments(int argc, char* argv[], string& inputPath, string& outputPath);

/**
 * @brief Wczytuje strukturę grafu z pliku tekstowego.
 *
 * Funkcja otwiera plik, usuwa z niego znaki formatowania (nawiasy, przecinki),
 * a następnie wczytuje pary liczb. Buduje zbiór wierzchołków oraz krawędzi.
 * Zapewnia, że w parze reprezentującej krawędź mniejsza liczba jest zawsze pierwsza.
 *
 * @param filename ścieżka do pliku z definicją grafu.
 * @param vertices Referencja do zbioru wierzchołków, który zostanie wypełniony.
 * @param edges Referencja do zbioru krawędzi, który zostanie wypełniony.
 * @return true Jeśli plik został poprawnie otwarty i wczytany.
 * @return false Jeśli wystąpił błąd otwarcia pliku.
 */
bool loadGraph(const string& filename, VertexSet& vertices, EdgeSet& edges);

/**
 * @brief Zapisuje wczytany graf do pliku (funkcja testowa).
 *
 * Służy do weryfikacji etapu 1 zadania. Zapisuje listę wierzchołków
 * oraz listę krawędzi w czytelnym formacie do wskazanego pliku.
 *
 * @param filename ścieżka do pliku wynikowego.
 * @param vertices Zbiór wczytanych wierzchołków.
 * @param edges Zbiór wczytanych krawędzi.
 */
void saveGraphDebug(const string& filename, const VertexSet& vertices, const EdgeSet& edges);

#endif