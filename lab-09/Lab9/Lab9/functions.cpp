//Paweł Kowalczyk © 2025

#include "functions.h"
#include <cmath>
#include <fstream>
#include <random>
#include <iostream>

using namespace std;

int rand_int(int low, int high) {
    static default_random_engine re{ random_device{}() };
    uniform_int_distribution<int> uid{ low, high };
    return uid(re);
}

string getTypeString(Type t) {
    return (t == SUMMER) ? "Letnie" : "Zimowe";
}

string getRelationString(CircleRelation r) {
    switch (r) {
    case DISJOINT_EXTERNAL: return "Rozlaczne zewnetrznie";
    case TANGENT_EXTERNAL: return "Styczne zewnetrznie";
    case INTERSECTING: return "Przecinajace sie";
    case TANGENT_INTERNAL: return "Styczne wewnetrznie";
    case DISJOINT_INTERNAL: return "Rozlaczne wewnetrznie (jeden w drugim)";
    case CONCENTRIC: return "Wspolsrodkowe";
    case SAME: return "Pokrywaja sie (to samo kolo)";
    default: return "Nieznane";
    }
}

Vector AddVectors(Vector v1, Vector v2) {
    Vector result;
    result.x = v1.x + v2.x;
    result.y = v1.y + v2.y;
    return result;
}

Vector SubtractVectors(Vector v1, Vector v2) {
    Vector result;
    result.x = v1.x - v2.x;
    result.y = v1.y - v2.y;
    return result;
}

double VectorLength(Vector v) {
    return sqrt(v.x * v.x + v.y * v.y);
}

Vector ScaleVector(Vector v, double scale) {
    Vector result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    return result;
}

double DotProduct(Vector v1, Vector v2) {
    return v1.x * v2.x + v1.y * v2.y;
}

void GenerateRandomVectors(int n, string filename) {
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

void FindFurthestPoints(string filename) {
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
            Vector diff = SubtractVectors(points[i], points[j]);
            double distance = VectorLength(diff);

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

bool IsLeapYear(Date d) {
    return (d.year % 4 == 0 && d.year % 100 != 0) || (d.year % 400 == 0);
}

int CompareDates(Date d1, Date d2) {
    if (d1.year != d2.year)
        return (d1.year > d2.year) ? 1 : -1;
    if (d1.month != d2.month)
        return (d1.month > d2.month) ? 1 : -1;
    if (d1.day != d2.day)
        return (d1.day > d2.day) ? 1 : -1;
    return 0;
}

bool IsValidDate(Date d) {
    if (d.month < 1 || d.month > 12) return false;
    if (d.day < 1) return false;

    int daysInMonth[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    if (IsLeapYear(d)) {
        daysInMonth[2] = 29;
    }

    if (d.day > daysInMonth[d.month]) return false;

    return true;
}

CircleRelation GetCircleRelation(Circle c1, Circle c2) {
    Vector distVec = SubtractVectors(c1.center, c2.center);
    double dist = VectorLength(distVec);

    double rSum = c1.radius + c2.radius;
    double rDiff = abs(c1.radius - c2.radius);

    if (dist == 0 && c1.radius == c2.radius) return SAME;
    if (dist == 0) return CONCENTRIC;
    if (dist > rSum) return DISJOINT_EXTERNAL;
    if (abs(dist - rSum) < 0.0001) return TANGENT_EXTERNAL;
    if (dist > rDiff && dist < rSum) return INTERSECTING;
    if (abs(dist - rDiff) < 0.0001) return TANGENT_INTERNAL;
    if (dist < rDiff) return DISJOINT_INTERNAL;

    return INTERSECTING;
}

bool AddPerson(People& people, const string& name, int age) {
    if (people.count >= people.size) {
        return false;
    }
    people.persons[people.count].name = name;
    people.persons[people.count].age = age;
    people.count++;
    return true;
}

void PrintPeople(const People& people) {
    cout << "Lista osob w strukturze (" << people.count << "/" << people.size << "):" << endl;
    for (int i = 0; i < people.count; i++) {
        cout << i + 1 << ". " << people.persons[i].name << " (" << people.persons[i].age << " lat)" << endl;
    }
}

vector<int> FindByName(const People& people, const string& name) {
    vector<int> indices;
    for (int i = 0; i < people.count; i++) {
        if (people.persons[i].name == name) {
            indices.push_back(i);
        }
    }
    return indices;
}

vector<int> FindByAgeRange(const People& people, int minAge, int maxAge) {
    vector<int> indices;
    for (int i = 0; i < people.count; i++) {
        if (people.persons[i].age >= minAge && people.persons[i].age <= maxAge) {
            indices.push_back(i);
        }
    }
    return indices;
}