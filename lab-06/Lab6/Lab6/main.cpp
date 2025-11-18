#include <iostream>
#include <random>
#include <fstream>
#include <string>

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

int main(){
    if (task1("numbers.txt", 10, 1, 100)) {
        cout << "Zapis powiodl sie!\n";
    }
    else {
        cout << "Blad zapisu do pliku!\n";
    }
}