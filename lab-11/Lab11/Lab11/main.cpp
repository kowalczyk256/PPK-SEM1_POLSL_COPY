//Paweł Kowalczyk © 2025

#include <iostream>
#include "exercises.hpp"

int main() {
    std::cout << "=== CZESC 1 ===" << std::endl;
    runTask1();

    const int arraySize = 5;
    int myArray[arraySize];
    fillArrayRandom(myArray, arraySize);
    printArray(myArray, arraySize);

    runTask4();

    std::cout << "\n=== CZESC 2: ZADANIE 7 (Reczna Tablica) ===" << std::endl;

    PeopleArray manualGroup;
    initPeopleArray(manualGroup, 2);

    addPersonArray(manualGroup, "Jan", 25);
    addPersonArray(manualGroup, "Alicja", 30);

    addPersonArray(manualGroup, "Piotr", 22);
    addPersonArray(manualGroup, "Ewa", 28);

    std::cout << "Lista osob (Tablica):" << std::endl;
    printPeopleArray(std::cout, manualGroup);

    freePeopleArray(manualGroup);
    std::cout << "Pamiec tablicy zwolniona." << std::endl;

    std::cout << "\n=== CZESC 2: ZADANIE 8 (Wektor) ===" << std::endl;

    PeopleVector vectorGroup;

    addPersonVector(vectorGroup, "Marek", 40);
    addPersonVector(vectorGroup, "Kasia", 35);
    addPersonVector(vectorGroup, "Tomek", 20);

    std::cout << "Lista osob (Wektor):" << std::endl;
    printPeopleVector(std::cout, vectorGroup);

    freePeopleVector(vectorGroup);
    std::cout << "Pamiec wektora zwolniona." << std::endl;

    return 0;
}