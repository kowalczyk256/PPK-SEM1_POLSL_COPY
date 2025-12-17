//Paweł Kowalczyk © 2025

#include <iostream>
#include <map>
#include <vector>
#include <string>
#include "functions.h"

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Blad: Nie podano nazwy pliku." << endl;
        cout << "Uzycie: " << argv[0] << " <nazwa_pliku.txt>" << endl;
        return 1;
    }

    string filename = argv[1];
    map<string, int> wordCounts;
    map<string, map<string, int>> pairCounts;

    analyzeFile(filename, wordCounts, pairCounts);

    if (wordCounts.empty()) {
        cout << "Blad: Plik jest pusty lub nie istnieje." << endl;
        return 0;
    }

    cout << "=== ZADANIE 1: Czestotliwosc slow ===" << endl;
    for (const auto& pair : wordCounts) {
        cout << "Slowo: '" << pair.first << "' | Wystapien: " << pair.second << endl;
    }
    cout << endl;

    cout << "=== ZADANIE 2: Czestotliwosc par slow ===" << endl;
    if (pairCounts.empty()) {
        cout << "Brak par (za malo slow w pliku)." << endl;
    }
    else {
        for (const auto& entry : pairCounts) {
            string firstWord = entry.first;
            for (const auto& subEntry : entry.second) {
                cout << "Para: '" << firstWord << " " << subEntry.first
                    << "' | Wystapien: " << subEntry.second << endl;
            }
        }
    }
    cout << endl;

    cout << "=== ZADANIE 3: Generowanie tekstu ===" << endl;
    string currentWord = weightedRandomChoice(wordCounts);
    cout << currentWord << " ";

    for (int i = 1; i < 30; i++) {
        if (pairCounts[currentWord].empty()) {
            currentWord = weightedRandomChoice(wordCounts);
        }
        else {
            currentWord = weightedRandomChoice(pairCounts[currentWord]);
        }
        cout << currentWord << " ";
    }
    cout << "\n\n";

    cout << "=== ZADANIE 4: Indeks slow (wiersze) ===" << endl;
    map<string, vector<int>> fileIndex = buildIndex(filename);

    for (const auto& entry : fileIndex) {
        cout << "Slowo: '" << entry.first << "' -> linie: ";
        for (size_t i = 0; i < entry.second.size(); i++) {
            cout << entry.second[i];
            if (i < entry.second.size() - 1) cout << ", ";
        }
        cout << endl;
    }

    return 0;
}