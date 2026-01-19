//Paweł Kowalczyk © 2025

#include <iostream>
#include <random>
#include "exercises.hpp"

int rand_int(int low, int high) {
    static std::default_random_engine re{ std::random_device{}() };
    using Dist = std::uniform_int_distribution<int>;
    static Dist uid{};
    return uid(re, Dist::param_type{ low, high });
}

void runTask1() {
    int numberA = 10;
    int* ptr = &numberA;

    std::cout << "Wartosc numberA przez wskaznik: " << *ptr << std::endl;

    *ptr = 20;
    std::cout << "Wartosc numberA po modyfikacji: " << numberA << std::endl;

    int numberB = 999;
    ptr = &numberB;

    std::cout << "Wartosc numberB przez wskaznik: " << *ptr << std::endl;

    *ptr = 555;
    std::cout << "Wartosc numberB po modyfikacji: " << numberB << std::endl;

    ptr = nullptr;
}

void printArray(const int* arr, int size) {
    std::cout << "Elementy tablicy: ";
    for (int i = 0; i < size; ++i) {
        std::cout << *(arr + i) << " ";
    }
    std::cout << std::endl;
}

void fillArrayRandom(int* arr, int size) {
    for (int i = 0; i < size; ++i) {
        *(arr + i) = rand_int(0, 99);
    }
}

void runTask4() {
    int* x = new int;
    *x = 17;
    std::cout << "Wartosc na stercie (wskaznik x): " << *x << std::endl;

    int* y = x;
    std::cout << "Adres w x: " << x << ", Adres w y: " << y << std::endl;

    delete y;
    std::cout << "Pamiec zwolniona przez wskaznik y." << std::endl;

    x = nullptr;
    y = nullptr;
}

void initPeopleArray(PeopleArray& people, int initialCapacity) {
    people.capacity = initialCapacity;
    people.count = 0;
    if (initialCapacity > 0) {
        people.elements = new Person * [initialCapacity];
    }
    else {
        people.elements = nullptr;
    }
}

bool addPersonArray(PeopleArray& people, const std::string& name, unsigned int age) {
    if (people.count == people.capacity) {
        std::cout << "[Zadanie 7] Brak miejsca. Relokacja tablicy (Resize)..." << std::endl;

        int newCapacity = (people.capacity == 0) ? 1 : people.capacity * 2;
        Person** newElements = new Person * [newCapacity];

        for (int i = 0; i < people.count; ++i) {
            newElements[i] = people.elements[i];
        }

        delete[] people.elements;
        people.elements = newElements;
        people.capacity = newCapacity;
    }

    people.elements[people.count] = new Person{ name, age };
    people.count++;

    return true;
}

void printPeopleArray(std::ostream& out, const PeopleArray& people) {
    for (int i = 0; i < people.count; ++i) {
        out << people.elements[i]->name << " (" << people.elements[i]->age << " lat)" << std::endl;
    }
}

void freePeopleArray(PeopleArray& people) {
    for (int i = 0; i < people.count; ++i) {
        delete people.elements[i];
    }
    delete[] people.elements;
    people.elements = nullptr;
    people.count = 0;
    people.capacity = 0;
}

void addPersonVector(PeopleVector& people, const std::string& name, unsigned int age) {
    people.elements.push_back(new Person{ name, age });
}

void printPeopleVector(std::ostream& out, const PeopleVector& people) {
    for (const auto* person : people.elements) {
        out << person->name << " (" << person->age << " lat)" << std::endl;
    }
}

void freePeopleVector(PeopleVector& people) {
    for (auto* person : people.elements) {
        delete person;
    }
    people.elements.clear();
}