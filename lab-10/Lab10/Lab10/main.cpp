#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <random>

using namespace std;

int rand_int(int low, int high) {
    static default_random_engine re{ random_device{}() };
    uniform_int_distribution<int> uid{ low, high };
    return uid(re);
}

string weightedRandomChoice(const map<string, int>& candidates) {
    if (candidates.empty()) return "";

    int totalCount = 0;
    for (const auto& pair : candidates) {
        totalCount += pair.second;
    }

    int randomValue = rand_int(0, totalCount - 1);

    for (const auto& pair : candidates) {
        randomValue -= pair.second;
        if (randomValue < 0) {
            return pair.first;
        }
    }
    return "";
}

void analyzeFile(string filename, map<string, int>& globalCounts, map<string, map<string, int>>& pairCounts) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Blad: Nie udalo sie otworzyc pliku o nazwie '" << filename << "'." << endl;
        return;
    }

    string prevWord, currWord;

    if (file >> prevWord) {
        globalCounts[prevWord]++;

        while (file >> currWord) {
            globalCounts[currWord]++;
            pairCounts[prevWord][currWord]++;

            prevWord = currWord;
        }
    }

    file.close();
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Blad: Nie podano nazwy pliku w parametrze." << endl;
        cout << "Prawidlowe uzycie: " << argv[0] << " <nazwa_pliku.txt>" << endl;
        return 1;
    }

    string filename = argv[1];

    map<string, int> wordCounts;
    map<string, map<string, int>> pairCounts;

    analyzeFile(filename, wordCounts, pairCounts);

    if (wordCounts.empty()) {
        cout << "Plik jest pusty lub nie udalo sie go odczytac." << endl;
        return 0;
    }

    cout << "=== ZADANIE 1: Czestotliwosc slow ===" << endl;
    for (const auto& pair : wordCounts) {
        cout << "Slowo: '" << pair.first << "' | Wystapien: " << pair.second << endl;
    }
    cout << endl;

    cout << "=== ZADANIE 2: Czestotliwosc par slow ===" << endl;
    if (pairCounts.empty()) {
        cout << "Brak par slow (plik zawiera za malo slow)." << endl;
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

    int wordsToGenerate = 30;
    string currentWord = weightedRandomChoice(wordCounts);

    cout << currentWord << " ";

    for (int i = 1; i < wordsToGenerate; i++) {
        if (pairCounts.count(currentWord) && !pairCounts[currentWord].empty()) {
            string nextWord = weightedRandomChoice(pairCounts[currentWord]);
            cout << nextWord << " ";
            currentWord = nextWord;
        }
        else {
            currentWord = weightedRandomChoice(wordCounts);
            cout << ". " << currentWord << " ";
        }
    }
    cout << endl;

    return 0;
}