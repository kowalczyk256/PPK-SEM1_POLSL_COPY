/**
 * @file graph_utils.h
 * @brief Plik nag³ówkowy zawieraj¹cy deklaracje struktur danych i funkcji pomocniczych.
 *
 * Plik ten definiuje niezbêdne typy danych do reprezentacji grafu (zbiory wierzcho³ków
 * i krawêdzi) oraz zapowiada funkcje odpowiedzialne za obs³ugê wejœcia/wyjœcia,
 * w tym parsowanie argumentów linii poleceñ i wczytywanie pliku z danymi.
 *
 * @author Pawe³ Kowalczyk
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
 * @brief Prosta struktura haszuj¹ca dla par liczb.
 * * Potrzebna, aby u¿ywaæ pair w unordered_set.
 * Zamienia parê liczb na jeden unikalny numer.
 */
struct PairHash {
    size_t operator()(const pair<int, int>& p) const {
        return p.first * 100000 + p.second;
    }
};

/**
 * @typedef VertexSet
 * @brief Alias dla typu zbioru wierzcho³ków.
 *
 * U¿ywamy unordered_set<int>, aby przechowywaæ unikalne numery wierzcho³ków.
 * Zbiór ten automatycznie ignoruje duplikaty i zapewnia szybki dostêp.
 */
using VertexSet = unordered_set<int>;

/**
 * @typedef EdgeSet
 * @brief Alias dla typu zbioru krawêdzi.
 *
 * U¿ywamy unordered_set z nasz¹ w³asn¹ struktur¹ haszuj¹c¹ PairHash.
 * Przechowuje pary wierzcho³ków (u, v) reprezentuj¹ce krawêdzie.
 */
using EdgeSet = unordered_set<pair<int, int>, PairHash>;

/**
 * @brief Parsuje argumenty przekazane z wiersza poleceñ.
 *
 * Funkcja analizuje tablicê argv w poszukiwaniu prze³¹czników:
 * -i (œcie¿ka wejœciowa)
 * -o (œcie¿ka wyjœciowa)
 *
 * @param argc Liczba argumentów (przekazana z funkcji main).
 * @param argv Tablica wskaŸników na argumenty (przekazana z funkcji main).
 * @param inputPath Referencja do stringa, gdzie zostanie zapisana œcie¿ka pliku wejœciowego.
 * @param outputPath Referencja do stringa, gdzie zostanie zapisana œcie¿ka pliku wyjœciowego.
 * @return true Jeœli znaleziono oba wymagane prze³¹czniki i ich wartoœci.
 * @return false Jeœli brakuje argumentów lub s¹ one niepoprawne.
 */
bool parseArguments(int argc, char* argv[], string& inputPath, string& outputPath);

/**
 * @brief Wczytuje strukturê grafu z pliku tekstowego.
 *
 * Funkcja otwiera plik, usuwa z niego znaki formatowania (nawiasy, przecinki),
 * a nastêpnie wczytuje pary liczb. Buduje zbiór wierzcho³ków oraz krawêdzi.
 * Zapewnia, ¿e w parze reprezentuj¹cej krawêdŸ mniejsza liczba jest zawsze pierwsza.
 *
 * @param filename Œcie¿ka do pliku z definicj¹ grafu.
 * @param vertices Referencja do zbioru wierzcho³ków, który zostanie wype³niony.
 * @param edges Referencja do zbioru krawêdzi, który zostanie wype³niony.
 * @return true Jeœli plik zosta³ poprawnie otwarty i wczytany.
 * @return false Jeœli wyst¹pi³ b³¹d otwarcia pliku.
 */
bool loadGraph(const string& filename, VertexSet& vertices, EdgeSet& edges);

/**
 * @brief Zapisuje wczytany graf do pliku (funkcja testowa).
 *
 * S³u¿y do weryfikacji etapu 1 zadania. Zapisuje listê wierzcho³ków
 * oraz listê krawêdzi w czytelnym formacie do wskazanego pliku.
 *
 * @param filename Œcie¿ka do pliku wynikowego.
 * @param vertices Zbiór wczytanych wierzcho³ków.
 * @param edges Zbiór wczytanych krawêdzi.
 */
void saveGraphDebug(const string& filename, const VertexSet& vertices, const EdgeSet& edges);

#endif