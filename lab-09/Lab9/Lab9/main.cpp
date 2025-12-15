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

struct Date {
    int year;
    int month;
    int day;
};

enum CircleRelation {
    DISJOINT_EXTERNAL,
    TANGENT_EXTERNAL,
    INTERSECTING,
    TANGENT_INTERNAL,
    DISJOINT_INTERNAL,
    CONCENTRIC,
    SAME
};

struct Circle {
    Vector center;
    double radius;
};

struct Person {
    string name;
    unsigned int age;
};

struct People {
    Person* persons;
    int size;
    int count;
};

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

int main() {
    Vector vector1 = { 3.0, 4.0 };
    Vector vector2 = { 1.0, 2.0 };
    string filename = "punkty.txt";

    cout << "======================================================================" << endl;
    cout << "                         ZADANIE 1: WEKTORY                           " << endl;
    cout << "======================================================================" << endl;

    cout << "Wektor 1: [" << vector1.x << ", " << vector1.y << "]" << endl;
    cout << "Wektor 2: [" << vector2.x << ", " << vector2.y << "]" << endl;
    cout << "----------------------------------------------------------------------" << endl;

    Vector sum = AddVectors(vector1, vector2);
    cout << "AddVectors: [" << sum.x << ", " << sum.y << "]" << endl;
    cout << "----------------------------------------------------------------------" << endl;

    Vector diff = SubtractVectors(vector1, vector2);
    cout << "SubtractVectors: [" << diff.x << ", " << diff.y << "]" << endl;
    cout << "----------------------------------------------------------------------" << endl;

    double length = VectorLength(vector1);
    cout << "VectorLength (Wektor 1): " << length << endl;
    cout << "----------------------------------------------------------------------" << endl;

    Vector scaled = ScaleVector(vector1, 2.0);
    cout << "ScaleVector (Wektor 1 * 2.0): [" << scaled.x << ", " << scaled.y << "]" << endl;
    cout << "----------------------------------------------------------------------" << endl;

    double dotProduct = DotProduct(vector1, vector2);
    cout << "DotProduct: " << dotProduct << endl;
    cout << "----------------------------------------------------------------------" << endl;

    GenerateRandomVectors(10, filename);
    cout << "----------------------------------------------------------------------" << endl;

    FindFurthestPoints(filename);
    cout << endl;

    Car myCar;
    myCar.wheels[0].type = SUMMER;
    myCar.wheels[1].type = WINTER;
    myCar.wheels[2].type = SUMMER;
    myCar.wheels[3].type = SUMMER;

    cout << "======================================================================" << endl;
    cout << "                         ZADANIE 2: SAMOCHOD                          " << endl;
    cout << "======================================================================" << endl;

    cout << "Stan poczatkowy:" << endl;
    for (int i = 0; i < 4; i++) {
        cout << "Kolo " << i << ": " << getTypeString(myCar.wheels[i].type) << endl;
    }
    cout << "----------------------------------------------------------------------" << endl;

    bool isConsistent = CheckCar(myCar);
    cout << "Wynik CheckCar (mieszane opony): " << (isConsistent ? "Prawda" : "Falsz") << endl;
    cout << "----------------------------------------------------------------------" << endl;

    SetType(myCar, WINTER);
    cout << "Uzyto SetType aby zmienic wszystkie na Zimowe." << endl;

    isConsistent = CheckCar(myCar);
    cout << "Wynik CheckCar (po zmianie): " << (isConsistent ? "Prawda" : "Falsz") << endl;
    cout << "----------------------------------------------------------------------" << endl;

    cout << "Stan koncowy:" << endl;
    for (int i = 0; i < 4; i++) {
        cout << "Kolo " << i << ": " << getTypeString(myCar.wheels[i].type) << endl;
    }
    cout << endl;

    cout << "======================================================================" << endl;
    cout << "                           ZADANIE 3: DATA                            " << endl;
    cout << "======================================================================" << endl;

    Date date1 = { 2024, 2, 29 };
    Date date2 = { 2023, 2, 29 };
    Date date3 = { 2024, 5, 15 };

    cout << "Data 1: " << date1.year << "-" << date1.month << "-" << date1.day << endl;
    cout << "Data 2: " << date2.year << "-" << date2.month << "-" << date2.day << endl;
    cout << "Data 3: " << date3.year << "-" << date3.month << "-" << date3.day << endl;
    cout << "----------------------------------------------------------------------" << endl;

    bool leap1 = IsLeapYear(date1);
    cout << "Czy rok " << date1.year << " jest przestepny? " << (leap1 ? "Tak" : "Nie") << endl;

    bool leap2 = IsLeapYear(date2);
    cout << "Czy rok " << date2.year << " jest przestepny? " << (leap2 ? "Tak" : "Nie") << endl;
    cout << "----------------------------------------------------------------------" << endl;

    bool valid1 = IsValidDate(date1);
    cout << "Czy Data 1 jest poprawna? " << (valid1 ? "Tak" : "Nie") << endl;

    bool valid2 = IsValidDate(date2);
    cout << "Czy Data 2 jest poprawna? " << (valid2 ? "Tak" : "Nie") << endl;
    cout << "----------------------------------------------------------------------" << endl;

    int comparison = CompareDates(date1, date3);
    cout << "Porownanie Data 1 vs Data 3: ";
    if (comparison == 0) cout << "Daty sa rowne";
    else if (comparison == 1) cout << "Data 1 jest pozniejsza";
    else cout << "Data 1 jest wczesniejsza";
    cout << endl;
    cout << endl;

    cout << "======================================================================" << endl;
    cout << "                          ZADANIE 4: OKREGI                           " << endl;
    cout << "======================================================================" << endl;

    Circle c1 = { {0.0, 0.0}, 5.0 };
    Circle c2 = { {8.0, 0.0}, 2.0 };
    Circle c3 = { {3.0, 0.0}, 1.0 };
    Circle c4 = { {0.0, 0.0}, 2.0 };
    Circle c5 = { {10.0, 10.0}, 2.0 };

    cout << "Okrag 1: Srodek[" << c1.center.x << ", " << c1.center.y << "], R=" << c1.radius << endl;
    cout << "Okrag 2: Srodek[" << c2.center.x << ", " << c2.center.y << "], R=" << c2.radius << endl;
    cout << "Okrag 3: Srodek[" << c3.center.x << ", " << c3.center.y << "], R=" << c3.radius << endl;
    cout << "Okrag 4: Srodek[" << c4.center.x << ", " << c4.center.y << "], R=" << c4.radius << endl;
    cout << "Okrag 5: Srodek[" << c5.center.x << ", " << c5.center.y << "], R=" << c5.radius << endl;
    cout << "----------------------------------------------------------------------" << endl;

    CircleRelation rel1 = GetCircleRelation(c1, c2);
    cout << "Relacja C1 i C2 (dystans > R+r): " << getRelationString(rel1) << endl;
    cout << "----------------------------------------------------------------------" << endl;

    CircleRelation rel2 = GetCircleRelation(c1, c3);
    cout << "Relacja C1 i C3 (dystans < R-r): " << getRelationString(rel2) << endl;
    cout << "----------------------------------------------------------------------" << endl;

    CircleRelation rel3 = GetCircleRelation(c1, c4);
    cout << "Relacja C1 i C4 (srodek ten sam, inne R): " << getRelationString(rel3) << endl;
    cout << "----------------------------------------------------------------------" << endl;

    CircleRelation rel4 = GetCircleRelation(c1, c5);
    cout << "Relacja C1 i C5: " << getRelationString(rel4) << endl;
    cout << "----------------------------------------------------------------------" << endl;
    cout << endl;

    cout << "######################################################################" << endl;
    cout << "                               CZESC 2                                " << endl;
    cout << "######################################################################" << endl;
    cout << endl;

    cout << "======================================================================" << endl;
    cout << "                   ZADANIE 1, 2, 3, 4 i 5: OSOBY                      " << endl;
    cout << "======================================================================" << endl;

    People myPeople;
    myPeople.size = 5;
    myPeople.count = 0;
    myPeople.persons = new Person[myPeople.size];

    cout << "Pojemnosc tablicy: " << myPeople.size << endl;
    cout << "----------------------------------------------------------------------" << endl;

    AddPerson(myPeople, "Jan", 25);
    AddPerson(myPeople, "Anna", 30);
    AddPerson(myPeople, "Piotr", 40);
    AddPerson(myPeople, "Katarzyna", 22);
    AddPerson(myPeople, "Jan", 45);

    PrintPeople(myPeople);
    cout << "----------------------------------------------------------------------" << endl;

    string searchName = "Jan";
    cout << "Szukanie imienia: " << searchName << endl;
    vector<int> foundNameIndices = FindByName(myPeople, searchName);

    if (foundNameIndices.empty()) {
        cout << "Nie znaleziono osoby o takim imieniu." << endl;
    }
    else {
        cout << "Znaleziono na indeksach (liczone od 0): ";
        for (int idx : foundNameIndices) {
            cout << idx << " ";
        }
        cout << endl;
    }
    cout << "----------------------------------------------------------------------" << endl;

    int minAge = 20;
    int maxAge = 29;
    cout << "Szukanie osob w wieku: " << minAge << " - " << maxAge << " lat" << endl;
    vector<int> foundAgeIndices = FindByAgeRange(myPeople, minAge, maxAge);

    if (foundAgeIndices.empty()) {
        cout << "Nie znaleziono osob w tym przedziale wiekowym." << endl;
    }
    else {
        cout << "Znaleziono na indeksach (liczone od 0): ";
        for (int idx : foundAgeIndices) {
            cout << idx << " ";
        }
        cout << endl;
    }
    cout << "----------------------------------------------------------------------" << endl;

    delete[] myPeople.persons;

    return 0;
}