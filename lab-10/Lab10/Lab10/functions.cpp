//Paweł Kowalczyk © 2025

#include "functions.h"
#include <iostream>
#include <fstream>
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