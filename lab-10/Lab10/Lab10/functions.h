//Paweł Kowalczyk © 2025

#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <string>
#include <map>
#include <vector>

int rand_int(int low, int high);
std::string weightedRandomChoice(const std::map<std::string, int>& candidates);
void analyzeFile(std::string filename, std::map<std::string, int>& globalCounts, std::map<std::string, std::map<std::string, int>>& pairCounts);
std::map<std::string, std::vector<int>> buildIndex(std::string filename);

#endif