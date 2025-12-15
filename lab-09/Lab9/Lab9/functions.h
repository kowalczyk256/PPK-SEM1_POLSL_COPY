//Paweł Kowalczyk © 2025

#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <vector>
#include <string>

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
    std::string name;
    unsigned int age;
};

struct People {
    Person* persons;
    int size;
    int count;
};

int rand_int(int low, int high);
std::string getTypeString(Type t);
std::string getRelationString(CircleRelation r);

Vector AddVectors(Vector v1, Vector v2);
Vector SubtractVectors(Vector v1, Vector v2);
double VectorLength(Vector v);
Vector ScaleVector(Vector v, double scale);
double DotProduct(Vector v1, Vector v2);
void GenerateRandomVectors(int n, std::string filename);
void FindFurthestPoints(std::string filename);

bool CheckCar(Car c);
void SetType(Car& c, Type t);

bool IsLeapYear(Date d);
int CompareDates(Date d1, Date d2);
bool IsValidDate(Date d);

CircleRelation GetCircleRelation(Circle c1, Circle c2);

bool AddPerson(People& people, const std::string& name, int age);
void PrintPeople(const People& people);
std::vector<int> FindByName(const People& people, const std::string& name);
std::vector<int> FindByAgeRange(const People& people, int minAge, int maxAge);

#endif