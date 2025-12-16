#include <iostream>
#include <fstream>
#include <string>
#include <map>

using namespace std;

map<string, int> countWordFrequencies(string filename) {
    map<string, int> wordCounts;
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Blad: Nie udalo sie otworzyc pliku o nazwie '" << filename << "'." << endl;
        return wordCounts;
    }

    string word;
    while (file >> word) {
        wordCounts[word]++;
    }

    file.close();
    return wordCounts;
}

map<string, map<string, int>> countPairFrequencies(string filename) {
    map<string, map<string, int>> pairCounts;

    ifstream file(filename);

    if (!file.is_open()) {
        return pairCounts;
    }

    string prevWord, currWord;

    if (file >> prevWord) {
        while (file >> currWord) {
            pairCounts[prevWord][currWord]++;
            prevWord = currWord;
        }
    }

    file.close();
    return pairCounts;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Blad: Nie podano nazwy pliku w parametrze." << endl;
        cout << "Prawidlowe uzycie: " << argv[0] << " <nazwa_pliku.txt>" << endl;
        return 1;
    }

    string inputFilename = argv[1];
    map<string, int> results = countWordFrequencies(inputFilename);

    if (!results.empty()) {
        cout << "--- Zadanie 1: Czestotliwosc slow ---" << endl;
        for (const auto& pair : results) {
            cout << "Slowo: " << pair.first << " | Liczba wystapien: " << pair.second << endl;
        }
    }

    cout << endl;

    map<string, map<string, int>> pairResults = countPairFrequencies(inputFilename);

    if (!pairResults.empty()) {
        cout << "--- Zadanie 2: Czestotliwosc par slow ---" << endl;

        for (const auto& entry : pairResults) {
            string firstWord = entry.first;
            map<string, int> secondWordsMap = entry.second;

            for (const auto& subEntry : secondWordsMap) {
                string secondWord = subEntry.first;
                int count = subEntry.second;

                cout << "Para: \"" << firstWord << " " << secondWord << "\" | Wystapila: " << count << " razy" << endl;
            }
        }
    }
    else {
        cout << "Nie znaleziono par slow (plik moze byc pusty lub miec tylko 1 slowo)." << endl;
    }

    return 0;
}