#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <sstream>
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
        if (randomValue < 0) return pair.first;
    }
    return "";
}

void analyzeFile(string filename, map<string, int>& globalCounts, map<string, map<string, int>>& pairCounts) {
    ifstream file(filename);
    if (!file.is_open()) return;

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

map<string, vector<int>> buildIndex(string filename) {
    map<string, vector<int>> index;
    ifstream file(filename);

    if (!file.is_open()) return index;

    string line;
    int lineNumber = 1;

    while (getline(file, line)) {
        stringstream ss(line);
        string word;
        while (ss >> word) {
            if (index[word].empty() || index[word].back() != lineNumber) {
                index[word].push_back(lineNumber);
            }
        }
        lineNumber++;
    }
    file.close();
    return index;
}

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