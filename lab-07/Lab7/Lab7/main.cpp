#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

bool parse_arguments(int argc, char* argv[], string& input_file, string& output_file) {
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "-i" && i + 1 < argc) {
            input_file = argv[++i];
        }
        else if (arg == "-o" && i + 1 < argc) {
            output_file = argv[++i];
        }
        else {
            cerr << "Nieznany lub niepelny argument: " << arg << endl;
            return false;
        }
    }
    if (input_file.empty() || output_file.empty()) {
        cerr << "Brak wymaganych argumentow -i lub -o" << endl;
        return false;
    }
    return true;
}

bool read_file(const string& filename, string& content) {
    ifstream file(filename);
    if (!file) {
        cerr << "Nie mozna otworzyc pliku: " << filename << endl;
        return false;
    }
    stringstream buffer;
    buffer << file.rdbuf();
    content = buffer.str();
    return true;
}

bool write_file(const string& filename, const string& content) {
    ofstream file(filename);
    if (!file) {
        cerr << "Nie mozna otworzyc pliku do zapisu: " << filename << endl;
        return false;
    }
    file << content;
    return true;
}

int main(int argc, char* argv[]) {
    string input_file, output_file;

    if (!parse_arguments(argc, argv, input_file, output_file)) {
        cerr << "Sposob uzycia: program -i plik_wejsciowy -o plik_wyjsciowy" << endl;
        return 1;
    }

    string file_content;
    if (!read_file(input_file, file_content)) {
        return 1;
    }

    if (!write_file(output_file, file_content)) {
        return 1;
    }

    cout << "Zawartosc zostala zapisana do pliku wyjsciowego: " << output_file << endl;

    return 0;
}
