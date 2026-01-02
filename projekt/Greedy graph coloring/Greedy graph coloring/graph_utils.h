/**
 * @file graph_utils.h
 * @brief Deklaracje struktur danych i funkcji do obsługi grafu.
 *
 * Plik zawiera definicje struktur potrzebnych do przechowywania grafu oraz
 * konfiguracji programu. Znajdują się tu również zapowiedzi funkcji
 * odpowiedzialnych za wczytywanie danych, obsługę argumentów i właściwy
 * algorytm kolorowania.
 *
 * @author Paweł Kowalczyk
 * @date 2026
 * @copyright Copyright (c) 2026. Wszelkie prawa zastrzeżone.
 */

#ifndef GRAPH_UTILS_H
#define GRAPH_UTILS_H

#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <utility>
#include <functional>

 // --- STRUKTURY DANYCH ---

 /**
  * @struct PairHash
  * @brief Struktura obliczająca unikalny skrót (hash) dla pary liczb.
  *
  * Jest to element techniczny wymagany przez C++, aby można było używać
  * pary (std::pair) jako elementu w zbiorze (std::unordered_set).
  * Wykorzystuje operacje bitowe (XOR i przesunięcia), aby pomieszać bity
  * obu liczb i stworzyć unikalny identyfikator dla krawędzi.
  */
struct PairHash {
    std::size_t operator()(const std::pair<int, int>& p) const {
        
        auto h1 = std::hash<int>{}(p.first);
        auto h2 = std::hash<int>{}(p.second);

        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

/**
 * @struct AppConfig
 * @brief Przechowuje ustawienia programu odczytane z linii poleceń.
 *
 * Służy do wygodnego przekazywania ścieżek do plików między funkcjami,
 * zamiast podawania wielu osobnych zmiennych.
 */
struct AppConfig {
    std::string inputPath;
    std::string outputPath;
};

/**
 * @struct Graph
 * @brief Główna struktura reprezentująca graf.
 *
 * Przechowuje wierzchołki i krawędzie w osobnych zbiorach.
 * Używamy unordered_set dla szybkości działania (brak duplikatów, szybkie wyszukiwanie).
 */
struct Graph {
    std::unordered_set<int> vertices;
    std::unordered_set<std::pair<int, int>, PairHash> edges;
};

// --- FUNKCJE ---

/**
 * @brief Odczytuje argumenty podane przy uruchomieniu programu.
 *
 * Sprawdza, czy użytkownik podał flagi -i (wejście) oraz -o (wyjście).
 * Jeśli tak, zapisuje ścieżki w strukturze config.
 *
 * @param argc Liczba argumentów (przekazana z main).
 * @param argv Tablica z argumentami (przekazana z main).
 * @param config Struktura, do której zostaną wpisane odczytane ścieżki.
 * @return true Jeśli udało się poprawnie odczytać oba parametry.
 * @return false Jeśli brakuje argumentów lub są błędne.
 */
bool parseArguments(int argc, char* argv[], AppConfig& config);

/**
 * @brief Wczytuje graf z pliku tekstowego.
 *
 * Funkcja otwiera plik i "czyści" go ze zbędnych znaków (nawiasy, przecinki),
 * zamieniając je na spacje. Następnie wczytuje pary liczb do struktury grafu.
 * Pilnuje, aby w krawędzi mniejsza liczba była zawsze pierwsza.
 *
 * @param config Struktura z konfiguracją (zawiera ścieżkę do pliku).
 * @param graph Struktura grafu, która zostanie wypełniona danymi.
 * @return true Jeśli plik został poprawnie wczytany.
 * @return false Jeśli nie udało się otworzyć pliku.
 */
bool loadGraph(const AppConfig& config, Graph& graph);

/**
 * @brief Wykonuje algorytm zachłannego kolorowania grafu.
 *
 * Jest to główna logika programu. Działa w pętli:
 * 1. Tworzy nową grupę dla koloru.
 * 2. Przegląda niepokolorowane wierzchołki.
 * 3. Jeśli wierzchołek nie ma sąsiada w obecnej grupie, dodaje go do niej.
 * 4. Zapisuje grupę do pliku wynikowego.
 *
 * @param config Struktura z konfiguracją (zawiera ścieżkę do pliku wynikowego).
 * @param graph Struktura grafu (zostanie zmodyfikowana - wierzchołki będą usuwane).
 */
void runGreedyColoring(const AppConfig& config, Graph& graph);

#endif