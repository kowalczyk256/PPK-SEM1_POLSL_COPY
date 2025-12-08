// Paweł Kowalczyk 2025 ©

#include "functions.h"
#include <random>
#include <algorithm>
#include <utility>
#include <fstream>
#include <iostream>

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

void task5c(vector<string>& imiona, vector<string>& nazwiska, vector<int>& lata, KryteriumSortowania kryterium, bool rosnaco) {
    size_t n = imiona.size();
    for (size_t i = 0; i < n - 1; ++i) {
        size_t best_idx = i;

        for (size_t j = i + 1; j < n; ++j) {
            bool lepszy = false;

            if (kryterium == KryteriumSortowania::Imie) {
                if (rosnaco) lepszy = imiona[j] < imiona[best_idx];
                else         lepszy = imiona[j] > imiona[best_idx];
            }
            else if (kryterium == KryteriumSortowania::Nazwisko) {
                if (rosnaco) lepszy = nazwiska[j] < nazwiska[best_idx];
                else         lepszy = nazwiska[j] > nazwiska[best_idx];
            }
            else if (kryterium == KryteriumSortowania::Rok) {
                if (rosnaco) lepszy = lata[j] < lata[best_idx];
                else         lepszy = lata[j] > lata[best_idx];
            }

            if (lepszy) {
                best_idx = j;
            }
        }

        swap(imiona[i], imiona[best_idx]);
        swap(nazwiska[i], nazwiska[best_idx]);
        swap(lata[i], lata[best_idx]);
    }
}

void task5d(string nazwa_pliku_wyjsciowego, vector<string>& imiona, vector<string>& nazwiska, vector<int>& lata) {
    task5c(imiona, nazwiska, lata, KryteriumSortowania::Rok, false);
    task5b(nazwa_pliku_wyjsciowego, imiona, nazwiska, lata, FormatZapisu::RokNazwiskoImie);
}