// Pawe³ Kowalczyk 2025 ©

#include <iostream>
#include <random>
#include <vector>
#include <algorithm>
#include <utility>
#include <fstream>
#include <string>

using namespace std;

int rand_int(int low, int high) {
    static default_random_engine re{ random_device{}() };
    uniform_int_distribution<int> uid{ low, high };
    return uid(re);
}

void task1(vector<int>& v, int N) {
    for (int i = 0; i < N; ++i) {
        v.push_back(rand_int(1, 100));
    }
}

void task2(vector<int>& v, int N) {
    for (int i = 0; i < N; ++i) {
        cout << v[i] << " ";
    }
    cout << endl;
}

void task3(vector<int>& v, int& min, int& max) {
    if (v.empty()) return;
    min = *min_element(v.begin(), v.end());
    max = *max_element(v.begin(), v.end());
}

void task4(vector<int>& v, int N) {
    for (int i = 0; i < N - 1; i++) {
        int min_idx = i;

        for (int j = i + 1; j < N; j++) {
            if (v[j] < v[min_idx])
                min_idx = j;
        }

        int temp = v[i];
        v[i] = v[min_idx];
        v[min_idx] = temp;
    }
}

void task5a(string nazwa_pliku, vector<string>& imiona, vector<string>& nazwiska, vector<int>& lata) {
    ifstream plik(nazwa_pliku);

    if (!plik.is_open()) {
        cerr << "Blad: Nie mozna otworzyc pliku " << nazwa_pliku << endl;
        return;
    }

    string imie, nazwisko;
    int rok;

    while (plik >> imie >> nazwisko >> rok) {
        imiona.push_back(imie);
        nazwiska.push_back(nazwisko);
        lata.push_back(rok);
    }

    plik.close();
}

enum class FormatZapisu {
    ImieNazwiskoRok,
    NazwiskoRokImie,
    RokNazwiskoImie
};

void task5b(string nazwa_pliku, const vector<string>& imiona, const vector<string>& nazwiska, const vector<int>& lata, FormatZapisu format) {
    ofstream plik(nazwa_pliku);

    if (!plik.is_open()) {
        cerr << "Blad: Nie mozna utworzyc pliku " << nazwa_pliku << endl;
        return;
    }

    size_t n = imiona.size();
    for (size_t i = 0; i < n; ++i) {
        switch (format) {
        case FormatZapisu::ImieNazwiskoRok:
            plik << imiona[i] << " " << nazwiska[i] << " " << lata[i];
            break;
        case FormatZapisu::NazwiskoRokImie:
            plik << nazwiska[i] << " " << lata[i] << " " << imiona[i];
            break;
        case FormatZapisu::RokNazwiskoImie:
            plik << lata[i] << " " << nazwiska[i] << " " << imiona[i];
            break;
        }
        plik << endl;
    }

    plik.close();
    cout << "Zapisano dane do pliku: " << nazwa_pliku << endl;
}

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
        cout << "Wczytano " << imiona.size() << " osob:" << endl;
        for (size_t i = 0; i < imiona.size(); ++i) {
            cout << i << ": " << imiona[i] << " " << nazwiska[i] << ", ur. " << lata_urodzenia[i] << endl;
        }

        cout << "---------------------------------------------------" << endl;

        task5b("wynik_format1.txt", imiona, nazwiska, lata_urodzenia, FormatZapisu::ImieNazwiskoRok);
        task5b("wynik_format2.txt", imiona, nazwiska, lata_urodzenia, FormatZapisu::NazwiskoRokImie);
    }
    else {
        cout << "Nie udalo sie wczytac danych (pusty plik lub brak pliku)." << endl;
    }
    cout << "---------------------------------------------------" << endl;

    return 0;
}