//Paweł Kowalczyk © 2025

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cctype>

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

string execute_remove(const string& text_to_clean) {
    string clean_text = "";
    for (size_t i = 0; i < text_to_clean.length(); ++i) {
        if (!isspace(text_to_clean[i])) {
            clean_text += text_to_clean[i];
        }
    }
    return clean_text;
}

string execute_remove_chars(const string& text_to_clean, const string& chars_to_remove) {
    string clean_text = "";
    for (size_t i = 0; i < text_to_clean.length(); ++i) {
        bool should_remove = false;
        for (size_t j = 0; j < chars_to_remove.length(); ++j) {
            if (text_to_clean[i] == chars_to_remove[j]) {
                should_remove = true;
                break;
            }
        }
        if (!should_remove) {
            clean_text += text_to_clean[i];
        }
    }
    return clean_text;
}

string execute_count(const string& text_to_check) {
    int space_count = 0;
    int tab_count = 0;

    for (size_t i = 0; i < text_to_check.length(); ++i) {
        if (text_to_check[i] == ' ') {
            space_count++;
        }
        else if (text_to_check[i] == '\t') {
            tab_count++;
        }
    }
    return "space:" + to_string(space_count) + " tab:" + to_string(tab_count);
}

string execute_count_chars(const string& text_to_check, const string& chars_to_count) {
    string result = "";

    for (size_t i = 0; i < chars_to_count.length(); ++i) {
        char target_char = chars_to_count[i];
        int counter = 0;

        for (size_t j = 0; j < text_to_check.length(); ++j) {
            if (text_to_check[j] == target_char) {
                counter++;
            }
        }

        result += target_char;
        result += ":" + to_string(counter) + " ";
    }

    return result;
}

string process_content(const string& raw_content) {
    stringstream ss(raw_content);
    string line;
    string result = "";

    while (getline(ss, line)) {
        size_t percent_pos = line.find('%');

        if (percent_pos != string::npos) {
            string text_part = line.substr(0, percent_pos);
            string command_part = line.substr(percent_pos + 1);

            size_t remove_pos = command_part.find("remove");
            size_t count_pos = command_part.find("count");

            if (remove_pos != string::npos) {
                string args = "";
                size_t args_start = remove_pos + 6;

                while (args_start < command_part.length() && isspace(command_part[args_start])) {
                    args_start++;
                }

                if (args_start < command_part.length()) {
                    args = command_part.substr(args_start);
                    result += execute_remove_chars(text_part, args) + "\n";
                }
                else {
                    result += execute_remove(text_part) + "\n";
                }
            }
            else if (count_pos != string::npos) {
                string args = "";
                size_t args_start = count_pos + 5;

                while (args_start < command_part.length() && isspace(command_part[args_start])) {
                    args_start++;
                }

                if (args_start < command_part.length()) {
                    args = command_part.substr(args_start);
                    result += execute_count_chars(text_part, args) + "\n";
                }
                else {
                    result += execute_count(text_part) + "\n";
                }
            }
            else {
                result += text_part + "\n";
            }
        }
        else {
            result += line + "\n";
        }
    }

    return result;
}

int main(int argc, char* argv[]) {
    string input_file, output_file;

    if (!parse_arguments(argc, argv, input_file, output_file)) {
        cerr << "Sposob uzycia: program -i plik_wejsciowy -o plik_wyjsciowy" << endl;
        return 1;
    }

    string raw_content;
    if (!read_file(input_file, raw_content)) {
        return 1;
    }

    string processed_content = process_content(raw_content);

    if (!write_file(output_file, processed_content)) {
        return 1;
    }

    cout << "Zawartosc zostala przetworzona i zapisana do: " << output_file << endl;

    return 0;
}