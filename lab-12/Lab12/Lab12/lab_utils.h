#ifndef LAB_UTILS_H
#define LAB_UTILS_H

#include <iostream>
#include <list>
#include <vector>
#include <string>

void printList(const std::list<int>& l, const std::string& msg = "");

void runListOperations();

using Graph = std::vector<std::list<int>>;

Graph readGraphFromFile(const std::string& filename);

void runDFS(const Graph& graph, int startNode);

#endif