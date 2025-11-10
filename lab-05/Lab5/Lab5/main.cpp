// Pawe³ Kowalczyk 2025 ©

#include <iostream>
#include <random>
#include <cmath>
using namespace std;

int rand_int(int low, int high)
{
    static default_random_engine re{random_device{}() };
    using Dist = uniform_int_distribution<int>;
    static Dist uid{};
    return uid(re, Dist::param_type{ low,high });
}

void task1(int& x, int& y) {
    x = x + y;
    y = x - y;
    x = x - y;
}

void task2(int tab[], int N) {
    for (int i = 0; i < N; i++) {
        tab[i] = rand_int(1, 100);
    }
}

double task3(double base, int exponent) {
    if (exponent == 0)
        return 1.0;

    double result = 1.0;
    int absExponent = exponent > 0 ? exponent : -exponent;

    for (int i = 0; i < absExponent; i++) {
        result *= base;
    }

    if (exponent < 0)
        return 1.0 / result;
    else
        return result;
}

double task4(int x1, int y1, int x2, int y2) {
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

void task5(int tab[], int N) {
    for (int i = 0; i < N; i++) {
        cout << tab[i] << " ";
    }
    cout << endl;
}

void task6(int tab[], int N, int Nmax) {
    if (N < 0) return;
    task6(tab, N - 1, Nmax);
    cout << tab[N];
    if (N != Nmax) cout << " ";
}

int task7a(int n) {
    if (n == 1 || n == 2) {
        return 1;
    }
    return task7a(n - 1) + task7a(n - 2);
}

int task7b(int n) {
    int a = 1;
    int b = 1;
    for (int i = 2; i < n; i++) {
        int temp = b;
        b = a + b;
        a = temp;
    }
    return b;
}

enum TypUkladu { oznaczony, sprzeczny, nieoznaczony };

TypUkladu task8(
    double a1, double b1, double c1,
    double a2, double b2, double c2,
    double& x8, double& y8
) {
    double W = a1 * b2 - a2 * b1;
    double Wx = c1 * b2 - c2 * b1;
    double Wy = a1 * c2 - a2 * c1;

    if (W != 0) {
        x8 = Wx / W;
        y8 = Wy / W;
        return oznaczony;
    }
    else if (Wx == 0 && Wy == 0) {
        return nieoznaczony;
    }
    else {
        return sprzeczny;
    }
}

void task9(int tab[], int N) {
    int min_idx = 0;

    for (int i = 0; i < N - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < N; j++) {
            if (tab[j] < tab[min_idx])
                min_idx = j;
        }
        int temp = tab[i];
        tab[i] = tab[min_idx];
        tab[min_idx] = temp;
    }

    cout << "Posortowana tablica: ";

    for (int i = 0; i < N; ++i) {
        cout << tab[i] << " ";
    }
    cout << endl;
}

enum TypRozwiazania { dwa_rozwiazania, jedno_rozwiazanie, brak_rozwiazan };

TypRozwiazania task10(double a, double b, double c, double& x110, double& x210) {
    if (a == 0) {
        if (b == 0) return brak_rozwiazan;
        x110 = -c / b;
        x210 = x110;
        return jedno_rozwiazanie;
    }

    double delta = b * b - 4 * a * c;
    if (delta > 0) {
        x110 = (-b - sqrt(delta)) / (2 * a);
        x210 = (-b + sqrt(delta)) / (2 * a);
        return dwa_rozwiazania;
    }
    else if (delta == 0) {
        x110 = -b / (2 * a);
        x210 = x110;
        return jedno_rozwiazanie;
    }
    else {
        return brak_rozwiazan;
    }
}

int task11(int N) {
    if (N == 0) return 0;
    return 2 * task10(N - 1) + 1;
}

int main() {
    int x = 5, y = 7;
    task1(x, y);
    cout << x << " " << y << endl;
	cout << "----------------------------------------------------" << endl;

    const int N = 10;
    int tab[N];
    task2(tab, N);

    for (int i = 0; i < N; i++) {
        cout << tab[i] << " ";
    }
	cout << endl;
    cout << "----------------------------------------------------" << endl;

    double base = 2.0;
    int exponent = -3;

    cout << base << " ^ " << exponent << " = " << task3(base, exponent) << endl;
    cout << "----------------------------------------------------" << endl;

    int x1 = 5, y1 = 3;
    int x2 = 14, y2 = 7;
    cout << "Odleglosc to: " << task4(x1, x2, y1, y2) << endl;
    cout << "----------------------------------------------------" << endl;

    //Tablica z zadania 2.
    cout << "Iteracja" << endl;
    task5(tab, N);
    cout << "----------------------------------------------------" << endl;

    //Tablica z zadania 2.
    cout << "Rekurencja" << endl;
    task6(tab, N - 1, N - 1);
    cout << endl;
    cout << "----------------------------------------------------" << endl;

    cout << task7a(7) << endl;
    cout << "----------------------------------------------------" << endl;

    cout << task7b(7) << endl;
    cout << "----------------------------------------------------" << endl;

    double a1, b1, c1, a2, b2, c2;
    double x8, y8;

    cout << "Podaj wspolczynniki pierwszego rownania (a1 b1 c1): ";
    cin >> a1 >> b1 >> c1;
    cout << "Podaj wspolczynniki drugiego rownania (a2 b2 c2): ";
    cin >> a2 >> b2 >> c2;

    TypUkladu result = task8(a1, b1, c1, a2, b2, c2, x8, y8);
    if (result == oznaczony) {
        cout << "Rozwiazanie ukladu rownan x = " << x8 << ", y = " << y8 << endl;
    }
    else if (result == nieoznaczony) {
        cout << "Uklad nieoznaczony, nieskonczenie wiele rozwiazan." << endl;
    }
    else {
        cout << "Uklad sprzeczny, brak rozwiazan." << endl;
    }
    cout << "----------------------------------------------------" << endl;

    //Tablica z zadania 2.
    task9(tab, N);
    cout << "----------------------------------------------------" << endl;

    double a, b, c, x110, x210;
    cout << "Podaj wspolczynniki a, b, c: ";
    cin >> a >> b >> c;

    TypRozwiazania wynik = task10(a, b, c, x110, x210);

    if (wynik == dwa_rozwiazania) {
        cout << "Dwa rozwiazania: x1 = " << x110 << ", x2 = " << x210 << endl;
    }
    else if (wynik == jedno_rozwiazanie) {
        cout << "Jedno rozwiazanie: x = " << x110 << endl;
    }
    else {
        cout << "Brak rozwiazan rzeczywistych." << endl;
    }
    cout << "----------------------------------------------------" << endl;

    int n;
    cout << "Podaj liczbe krazkow: ";
    cin >> n;
    int moves = task11(n);
    cout << "Minimalna liczba ruchow: " << moves << endl;

    return 0;
}
