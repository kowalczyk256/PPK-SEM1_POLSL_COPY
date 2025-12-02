// Pawe³ Kowalczyk 2025 ©

#include <iostream>
#include <random>
#include <vector>
#include <algorithm>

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

void task3(vector<int>& v, int &min, int &max) {
    min = *min_element(v.begin(), v.end());
    max = *max_element(v.begin(), v.end());
}

int main() {
    vector<int> v;
    task1(v, 10);
    cout << "Wykonano task1" << endl;
    cout << "---------------------------------------------------" << endl;

    task2(v, 10);
    cout << "---------------------------------------------------" << endl;

    int min, max;

    task3(v, min, max);
    cout << "Min: " << min << " Max: " << max << endl;
    cout << "---------------------------------------------------" << endl;

	return 0;
}
