// Paweł Kowalczyk 2025 ©

#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <vector>
#include <string>
#include <iostream>

using namespace std;

enum class FormatZapisu {
    ImieNazwiskoRok,
    NazwiskoRokImie,
    RokNazwiskoImie
};

enum class KryteriumSortowania {
    Imie,
    Nazwisko,
    Rok
};

int rand_int(int low, int high);
void task1(vector<int>& v, int N);
void task2(vector<int>& v, int N);
void task3(vector<int>& v, int& min, int& max);
void task4(vector<int>& v, int N);
void task5a(string nazwa_pliku, vector<string>& imiona, vector<string>& nazwiska, vector<int>& lata);
void task5b(string nazwa_pliku, const vector<string>& imiona, const vector<string>& nazwiska, const vector<int>& lata, FormatZapisu format);
void task5c(vector<string>& imiona, vector<string>& nazwiska, vector<int>& lata, KryteriumSortowania kryterium, bool rosnaco);
void task5d(string nazwa_pliku_wyjsciowego, vector<string>& imiona, vector<string>& nazwiska, vector<int>& lata);

#endif