// Paweł Kowalczyk 2025 ©

#include <iostream>
#include <vector>
#include "functions.h"

using namespace std;

int main() {
    vector<int> v;
    task1(v, 10);
    cout << "Wykonano task1" << endl;
    cout << "---------------------------------------------------" << endl;

    task2(v, 10);
    cout << "---------------------------------------------------" << endl;

    int min = 0, max = 0;

    task3(v, min, max);
    cout << "Min: " << min << " Max: " << max << endl;
    cout << "---------------------------------------------------" << endl;

    task4(v, 10);
    cout << "Posortowany wektor:" << endl;
    task2(v, 10);
    cout << "---------------------------------------------------" << endl;

    vector<string> imiona;
    vector<string> nazwiska;
    vector<int> lata_urodzenia;

    task5a("osoby.txt", imiona, nazwiska, lata_urodzenia);

    if (!imiona.empty()) {
        cout << "Wczytano " << imiona.size() << " osob." << endl;

        cout << "---------------------------------------------------" << endl;

        task5d("wynik_task5d.txt", imiona, nazwiska, lata_urodzenia);

        for (size_t i = 0; i < imiona.size(); ++i) {
            cout << lata_urodzenia[i] << " " << nazwiska[i] << " " << imiona[i] << endl;
        }
    }
    else {
        cout << "Nie udalo sie wczytac danych (pusty plik lub brak pliku)." << endl;
    }
    cout << "---------------------------------------------------" << endl;

    return 0;
}