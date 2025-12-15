#include <iostream>
#include <cmath>
#include <fstream>
#include <vector>
#include <string>
#include <random>

using namespace std;

struct Vector {
    double x;
    double y;
};

enum Type {
    SUMMER,
    WINTER
};

struct Wheel {
    Type type;
};

struct Car {
    Wheel wheels[4];
};

int rand_int(int low, int high) {
    static default_random_engine re{ random_device{}() };
    uniform_int_distribution<int> uid{ low, high };
    return uid(re);
}

string getTypeString(Type t) {
    return (t == SUMMER) ? "Letnie" : "Zimowe";
}

Vector task1a(Vector v1, Vector v2) {
    Vector result;
    result.x = v1.x + v2.x;
    result.y = v1.y + v2.y;
    return result;
}

Vector task1b(Vector v1, Vector v2) {
    Vector result;
    result.x = v1.x - v2.x;
    result.y = v1.y - v2.y;
    return result;
}

double task1c(Vector v) {
    return sqrt(v.x * v.x + v.y * v.y);
}

Vector task1d(Vector v, double scale) {
    Vector result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    return result;
}

double task1e(Vector v1, Vector v2) {
    return v1.x * v2.x + v1.y * v2.y;
}

void task1f(int n, string filename) {
    ofstream file(filename);
    if (file.is_open()) {
        for (int i = 0; i < n; i++) {
            double rx = rand_int(0, 1000) / 10.0;
            double ry = rand_int(0, 1000) / 10.0;
            file << rx << " " << ry << endl;
        }
        file.close();
        cout << "Generowanie: Zapisano " << n << " wektorow do pliku " << filename << endl;
    }
}

void task1g(string filename) {
    ifstream file(filename);
    vector<Vector> points;
    double loadedX, loadedY;

    if (!file.is_open()) {
        return;
    }

    while (file >> loadedX >> loadedY) {
        points.push_back({ loadedX, loadedY });
    }
    file.close();

    if (points.size() < 2) {
        return;
    }

    double maxDistance = -1.0;
    Vector p1 = { 0, 0 }, p2 = { 0, 0 };

    for (size_t i = 0; i < points.size(); i++) {
        for (size_t j = i + 1; j < points.size(); j++) {
            Vector diff = task1b(points[i], points[j]);
            double distance = task1c(diff);

            if (distance > maxDistance) {
                maxDistance = distance;
                p1 = points[i];
                p2 = points[j];
            }
        }
    }

    cout << "Najdalsze punkty: [" << p1.x << ", " << p1.y << "] i [" << p2.x << ", " << p2.y << "]" << endl;
    cout << "Odleglosc: " << maxDistance << endl;
}

bool CheckCar(Car c) {
    Type firstType = c.wheels[0].type;
    for (int i = 1; i < 4; i++) {
        if (c.wheels[i].type != firstType) {
            return false;
        }
    }
    return true;
}

void SetType(Car& c, Type t) {
    for (int i = 0; i < 4; i++) {
        c.wheels[i].type = t;
    }
}

int main() {
    Vector vector1 = { 3.0, 4.0 };
    Vector vector2 = { 1.0, 2.0 };
    string filename = "punkty.txt";

    cout << "=== ZADANIE 1: WEKTORY ===" << endl;
    cout << "Wektor 1: [" << vector1.x << ", " << vector1.y << "]" << endl;
    cout << "Wektor 2: [" << vector2.x << ", " << vector2.y << "]" << endl;
    cout << "----------------------------------------" << endl;

    Vector sum = task1a(vector1, vector2);
    cout << "Suma: [" << sum.x << ", " << sum.y << "]" << endl;
    cout << "----------------------------------------" << endl;

    Vector diff = task1b(vector1, vector2);
    cout << "Roznica: [" << diff.x << ", " << diff.y << "]" << endl;
    cout << "----------------------------------------" << endl;

    double length = task1c(vector1);
    cout << "Dlugosc (Wektor 1): " << length << endl;
    cout << "----------------------------------------" << endl;

    Vector scaled = task1d(vector1, 2.0);
    cout << "Skalowanie (Wektor 1 * 2.0): [" << scaled.x << ", " << scaled.y << "]" << endl;
    cout << "----------------------------------------" << endl;

    double dotProduct = task1e(vector1, vector2);
    cout << "Iloczyn skalarny: " << dotProduct << endl;
    cout << "----------------------------------------" << endl;

    task1f(10, filename);
    cout << "----------------------------------------" << endl;

    task1g(filename);
    cout << "----------------------------------------" << endl;
    cout << endl;

    Car myCar;
    myCar.wheels[0].type = SUMMER;
    myCar.wheels[1].type = WINTER;
    myCar.wheels[2].type = SUMMER;
    myCar.wheels[3].type = SUMMER;

    cout << "=== ZADANIE 2: SAMOCHOD ===" << endl;
    cout << "Stan poczatkowy:" << endl;
    for (int i = 0; i < 4; i++) {
        cout << "Kolo " << i << ": " << getTypeString(myCar.wheels[i].type) << endl;
    }
    cout << "----------------------------------------" << endl;

    bool isConsistent = CheckCar(myCar);
    cout << "Wynik CheckCar (mieszane opony): " << (isConsistent ? "Prawda" : "Falsz") << endl;
    cout << "----------------------------------------" << endl;

    SetType(myCar, WINTER);
    cout << "Uzyto SetType aby zmienic wszystkie na Zimowe." << endl;

    isConsistent = CheckCar(myCar);
    cout << "Wynik CheckCar (po zmianie): " << (isConsistent ? "Prawda" : "Falsz") << endl;
    cout << "----------------------------------------" << endl;

    cout << "Stan koncowy:" << endl;
    for (int i = 0; i < 4; i++) {
        cout << "Kolo " << i << ": " << getTypeString(myCar.wheels[i].type) << endl;
    }
    cout << "----------------------------------------" << endl;

    return 0;
}