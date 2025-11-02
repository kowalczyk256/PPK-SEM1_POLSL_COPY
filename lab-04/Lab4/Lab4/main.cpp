// Pawe³ Kowalczyk 2025 ©

#include<iostream>
#include <random>

using namespace std;

int rand_int(int low, int high)
{
    static default_random_engine re{ random_device{}() };
    using Dist = uniform_int_distribution<int>;
    static Dist uid{};
    return uid(re, Dist::param_type{ low,high });
}

void task1() {
    constexpr int N = 6;
    int tab[N];
    for (int i = 0; i < N; ++i) {
        tab[i] = rand_int(1, 100);
    }
    for (int i = 0; i < N; ++i) {
        cout << tab[i] << " ";
    }

    int sminIdx = 0;

    for (int i = 0; i < N; ++i) {
        if (tab[i] < tab[sminIdx]) {
            sminIdx = i;
        }
	}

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

	cout << "\nMin index: " << sminIdx << endl;
	cout << "Posortowana tablica: ";

    for (int i = 0; i < N; ++i) {
        cout << tab[i] << " ";
    }
}

void task2() {
    constexpr int N = 3;
    constexpr int M = 4;
    int tab[N][M];
    int transposed[M][N];

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            tab[i][j] = rand_int(1, 100);
        }
    }

    cout << "Tablica oryginalna:\n";
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            cout << tab[i][j] << "\t";
        }
        cout << endl;
    }

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            transposed[j][i] = tab[i][j];
        }
    }

    cout << "\nTablica transponowana:\n";
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            cout << transposed[i][j] << "\t";
        }
        cout << endl;
    }
}

void task3() {
    const int N = 6;
    int tab[N][N];

    int current = 1;
    int left = 0, right = N - 1, top = 0, bottom = N - 1;

    while (left <= right && top <= bottom) {
        for (int col = left; col <= right; ++col)
            tab[top][col] = current++;
        top++;
        for (int row = top; row <= bottom; ++row)
            tab[row][right] = current++;
        right--;
        for (int col = right; col >= left; --col)
            tab[bottom][col] = current++;
        bottom--;
        for (int row = bottom; row >= top; --row)
            tab[row][left] = current++;
        left++;
    }

    for (int row = 0; row < N; ++row) {
        for (int col = 0; col < N; ++col) {
            cout << tab[row][col] << "\t";
        }
        cout << endl;
    }
}

int main(){
    task1();
	cout << "\n---------------------------------------------------" << endl;
    task2();
    cout << "\n---------------------------------------------------" << endl;
    task3();

	return 0;
}