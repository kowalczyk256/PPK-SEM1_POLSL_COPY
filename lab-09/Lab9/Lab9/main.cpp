#include <iostream>
#include <cmath>
#include <fstream>
#include <vector>
#include <string>
#include <random>

using namespace std;

struct Wektor {
    double x;
    double y;
};

int rand_int(int low, int high) {
    static default_random_engine re{ random_device{}() };
    uniform_int_distribution<int> uid{ low, high };
    return uid(re);
}

Wektor task1a(Wektor w1, Wektor w2) {
    Wektor wynik;
    wynik.x = w1.x + w2.x;
    wynik.y = w1.y + w2.y;
    return wynik;
}

Wektor task1b(Wektor w1, Wektor w2) {
    Wektor wynik;
    wynik.x = w1.x - w2.x;
    wynik.y = w1.y - w2.y;
    return wynik;
}

double task1c(Wektor w) {
    return sqrt(w.x * w.x + w.y * w.y);
}

Wektor task1d(Wektor w, double skala) {
    Wektor wynik;
    wynik.x = w.x * skala;
    wynik.y = w.y * skala;
    return wynik;
}

double task1e(Wektor w1, Wektor w2) {
    return w1.x * w2.x + w1.y * w2.y;
}

void task1f(int n, string nazwaPliku) {
    ofstream plik(nazwaPliku);
    if (plik.is_open()) {
        for (int i = 0; i < n; i++) {
            double rx = rand_int(0, 1000) / 10.0;
            double ry = rand_int(0, 1000) / 10.0;
            plik << rx << " " << ry << endl;
        }
        plik.close();
        cout << "Generowanie: Zapisano " << n << " wektorow do pliku " << nazwaPliku << endl;
    }
}

void task1g(string nazwaPliku) {
    ifstream plik(nazwaPliku);
    vector<Wektor> punkty;
    double wczytaneX, wczytaneY;

    if (!plik.is_open()) {
        return;
    }

    while (plik >> wczytaneX >> wczytaneY) {
        punkty.push_back({ wczytaneX, wczytaneY });
    }
    plik.close();

    if (punkty.size() < 2) {
        return;
    }

    double maxDystans = -1.0;
    Wektor p1 = { 0, 0 }, p2 = { 0, 0 };

    for (size_t i = 0; i < punkty.size(); i++) {
        for (size_t j = i + 1; j < punkty.size(); j++) {
            Wektor diff = task1b(punkty[i], punkty[j]);
            double dystans = task1c(diff);

            if (dystans > maxDystans) {
                maxDystans = dystans;
                p1 = punkty[i];
                p2 = punkty[j];
            }
        }
    }

    cout << "Najdalsze punkty: [" << p1.x << ", " << p1.y << "] i [" << p2.x << ", " << p2.y << "]" << endl;
    cout << "Odleglosc: " << maxDystans << endl;
}

int main() {
    Wektor wektor1 = { 3.0, 4.0 };
    Wektor wektor2 = { 1.0, 2.0 };
    string nazwaPliku = "punkty.txt";

    cout << "Wektor 1: [" << wektor1.x << ", " << wektor1.y << "]" << endl;
    cout << "Wektor 2: [" << wektor2.x << ", " << wektor2.y << "]" << endl;
    cout << "----------------------------------------" << endl;

    Wektor suma = task1a(wektor1, wektor2);
    cout << "Suma: [" << suma.x << ", " << suma.y << "]" << endl;
    cout << "----------------------------------------" << endl;

    Wektor roznica = task1b(wektor1, wektor2);
    cout << "Roznica: [" << roznica.x << ", " << roznica.y << "]" << endl;
    cout << "----------------------------------------" << endl;

    double dlugosc = task1c(wektor1);
    cout << "Dlugosc (wektor 1): " << dlugosc << endl;
    cout << "----------------------------------------" << endl;

    Wektor przeskalowany = task1d(wektor1, 2.0);
    cout << "Skalowanie (wektor 1 * 2.0): [" << przeskalowany.x << ", " << przeskalowany.y << "]" << endl;
    cout << "----------------------------------------" << endl;

    double iloczyn = task1e(wektor1, wektor2);
    cout << "Iloczyn skalarny: " << iloczyn << endl;
    cout << "----------------------------------------" << endl;

    task1f(10, nazwaPliku);
    cout << "----------------------------------------" << endl;

    task1g(nazwaPliku);
    cout << "----------------------------------------" << endl;

    return 0;
}