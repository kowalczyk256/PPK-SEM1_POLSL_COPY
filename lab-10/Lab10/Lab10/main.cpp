#include <iostream>
#include <fstream>
#include <string>
#include <map>

using namespace std;


map<string, int> countWordFrequencies(string filename) {
    map<string, int> wordCounts;
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Blad: Nie udalo siê otworzyc pliku o nazwie '" << filename << "'." << endl;
        return wordCounts;
    }

    string word;
    while (file >> word) {
        wordCounts[word]++;
    }

    file.close();
    return wordCounts;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Blad: Nie podano nazwy pliku w parametrze." << std::endl;
        std::cout << "Prawidlowe uzycie: " << argv[0] << " <nazwa_pliku.txt>" << std::endl;
        return 1;
    }

    std::string inputFilename = argv[1];
    std::map<std::string, int> results = countWordFrequencies(inputFilename);

    if (!results.empty()) {
        std::cout << "--- Wyniki analizy pliku: " << inputFilename << " ---" << std::endl;
        for (const auto& pair : results) {
            std::cout << "Slowo: " << pair.first << " | Liczba wystapien: " << pair.second << std::endl;
        }
    }

    return 0;
}