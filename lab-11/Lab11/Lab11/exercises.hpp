//Paweł Kowalczyk © 2025

#ifndef EXERCISES_HPP
#define EXERCISES_HPP

#include <string>
#include <iostream>
#include <vector>

void runTask1();
void printArray(const int* arr, int size);
void fillArrayRandom(int* arr, int size);
void runTask4();

struct Person {
    std::string name;
    unsigned int age;
};

struct PeopleArray {
    Person** elements;
    int capacity;
    int count;
};

void initPeopleArray(PeopleArray& people, int initialCapacity);
bool addPersonArray(PeopleArray& people, const std::string& name, unsigned int age);
void printPeopleArray(std::ostream& out, const PeopleArray& people);
void freePeopleArray(PeopleArray& people);

struct PeopleVector {
    std::vector<Person*> elements;
};

void addPersonVector(PeopleVector& people, const std::string& name, unsigned int age);
void printPeopleVector(std::ostream& out, const PeopleVector& people);
void freePeopleVector(PeopleVector& people);

#endif