// Paweł Kowalczyk 2025 ©

#include <iostream>
#include <random>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <iomanip>
#include <sstream>
#include <cctype>

using namespace std;

int rand_int(int low, int high)
{
    static default_random_engine re{ random_device{}() };
    uniform_int_distribution<int> uid{ low, high };
    return uid(re);
}

bool task1(const string& filename, int N, int d, int g) {
    ofstream file(filename);
    if (!file.is_open()) return false;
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
    if (!file.is_open()) return 0;
    vector<int> numbers;
    double sum = 0;
    double sum_sq_diff = 0;
    string line;
    N = 0;
    while (getline(file, line)) {
        int num = stoi(line);
        numbers.push_back(num);
        sum += num;
        ++N;
    }
    avg = (N > 0) ? sum / N : 0;
    if (N > 0) {
        for (int val : numbers) {
            sum_sq_diff += pow(val - avg, 2);
        }
        sd = (N > 1) ? sqrt(sum_sq_diff / (N - 1)) : 0;
    }
    file.close();
    return 1;
}

bool task3(const string& filename, int rows, int cols) {
    ofstream file(filename);
    if (!file.is_open()) return false;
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

void task4(istream& input, ostream& output) {
    double num;
    double min_val, max_val, sum;
    bool is_first = true;
    while (input >> num) {
        if (is_first) {
            min_val = num;
            max_val = num;
            sum = num;
            is_first = false;
        }
        else {
            if (num < min_val) min_val = num;
            if (num > max_val) max_val = num;
            sum += num;
        }
    }
    if (!is_first) {
        output << "Min: " << min_val << ", Max: " << max_val << ", Sum: " << sum << endl;
    }
    else {
        output << "Brak danych liczbowych." << endl;
    }
    input.clear();
}

bool task5(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) return false;

    int counts[26] = { 0 };
    char c;

    while (file.get(c)) {
        c = tolower(c);
        if (c >= 'a' && c <= 'z') {
            counts[c - 'a']++;
        }
    }
    file.close();

    for (int i = 0; i < 26; ++i) {
        if (counts[i] > 0) {
            cout << (char)(i + 'a') << " " << counts[i] << endl;
        }
    }
    return true;
}

int main() {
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

    cout << "Testowanie funkcji zadanie 4 (min, max, sum)" << endl;

    cout << "a) Plik -> Plik (result_a.txt)" << endl;
    ifstream inFileA("numbers.txt");
    ofstream outFileA("result_a.txt");
    task4(inFileA, outFileA);

    cout << "b) Klawiatura -> Plik (Wpisz liczby, zakoncz litera): ";
    ofstream outFileB("result_b.txt");
    task4(cin, outFileB);
    cin.clear();
    string junkB;
    getline(cin, junkB);
    cout << "   Zapisano w result_b.txt" << endl;

    cout << "c) StringStream -> Plik (result_c.txt)" << endl;
    istringstream issC("1.5 2.5 3.5");
    ofstream outFileC("result_c.txt");
    task4(issC, outFileC);

    cout << "d) Plik -> Ekran: ";
    ifstream inFileD("numbers.txt");
    task4(inFileD, cout);

    cout << "e) Klawiatura -> Ekran (Wpisz liczby, zakoncz litera): ";
    task4(cin, cout);
    cin.clear();
    string junkE;
    getline(cin, junkE);

    cout << "f) StringStream -> Ekran: ";
    istringstream issF("10 20 30 -5");
    task4(issF, cout);

    cout << "g) Plik -> StringStream: ";
    ifstream inFileG("numbers.txt");
    ostringstream ossG;
    task4(inFileG, ossG);
    cout << ossG.str();

    cout << "h) Klawiatura -> StringStream (Wpisz liczby, zakoncz litera): ";
    ostringstream ossH;
    task4(cin, ossH);
    cout << "   Wynik z bufora: " << ossH.str();
    cin.clear();
    string junkH;
    getline(cin, junkH);

    cout << "i) StringStream -> StringStream: ";
    istringstream issI("100 200 50");
    ostringstream ossI;
    task4(issI, ossI);
    cout << ossI.str();

    cout << "----------------------------------------------------" << endl;

    ofstream textFile("tekst.txt");
    textFile << "ala ma lwa.";
    textFile.close();

    if (!task5("tekst.txt")) {
        cout << "Blad odczytu pliku." << endl;
    }
    
    return 0;
}