#include <iostream>
#include <random>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <iomanip>

using namespace std;

int rand_int(int low, int high)
{
    static default_random_engine re{ random_device{}() };
    using Dist = uniform_int_distribution<int>;
    static Dist uid{};
    return uid(re, Dist::param_type{ low,high });
}

bool task1(const std::string& filename, int N, int d, int g) {
    ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    for (int i = 0; i < N; ++i) {
        int randomNum = rand_int(d, g);
        file << randomNum << "\n";
        if (!file) {
            file.close();
            return false;
        }
    }

    file.close();
    return true;
}

int task2(const string& filename, int& N, double& avg, double& sd) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    vector<int> numbers;
    double sum_sq_diff = 0;
    string line;

    while (getline(file, line)) {
        int num = stoi(line);
        numbers.push_back(num);
        avg = avg + num;
        ++N;
    }

    avg = avg / N;
    
    for (int val : numbers) {
        sum_sq_diff += pow(val - avg, 2);
    }

    sd = (N > 1) ? sqrt(sum_sq_diff / (N - 1)) : 0;

    file.close();
    return 1;
}

bool task3(const string& filename, int rows, int cols) {
    ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    int max_num = rows * cols;
    int width = to_string(max_num).length() + 2;

    if (width < 4) width = 4;

    file << setw(width) << " " << "|";

    for (int j = 1; j <= cols; ++j) {
        file << setw(width) << j;
    }
    file << "\n";

    file << string(width, '-') << "+" << string(width * cols, '-') << "\n";

    for (int i = 1; i <= rows; ++i) {
        file << setw(width) << i << "|";

        for (int j = 1; j <= cols; ++j) {
            file << setw(width) << (i * j);
        }
        file << "\n";
    }

    file.close();
    return true;
}

int main(){
    if (task1("numbers.txt", 10, 1, 100)) {
        cout << "Zapis powiodl sie!\n";
    }
    else {
        cout << "Blad zapisu do pliku!\n";
    }
    cout << "----------------------------------------------------" << endl;

    int N = 0;
    double avg = 0;
    double sd = 0;
    string filename = "numbers.txt";

    task2(filename, N, avg, sd);
    cout << "Ilosc liczb w pliku: " << N << ", srednia liczb: " << avg << ", odchylenie standardowe: " << sd << endl;
    cout << "----------------------------------------------------" << endl;


    if (task3("table.txt", 6, 6)) {
        cout << "Zapisano tabliczke mnozenia do pliku table.txt" << endl;
    }
    cout << "----------------------------------------------------" << endl;

    return 0;
}