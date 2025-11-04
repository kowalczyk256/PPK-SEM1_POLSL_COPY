#include <iostream>
#include <random>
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
    return 0;
}
