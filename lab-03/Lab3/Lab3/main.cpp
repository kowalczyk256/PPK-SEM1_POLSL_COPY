//Paweł Kowalczyk © 2025

#include <iostream>
#include <random>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>

using namespace std; 

void task1a()
{
	int number;
	cout << "Podaj liczbe calkowita >> ";
	cin >> number;

	cout << "Petla for: " << endl;
	for (int i = 1; i <= number; i++)
	{
		cout << i << endl;
	}

	cout << "Petla while: " << endl;
	int j = 1;
	while (j <= number)
	{
		cout << j << endl;
		j++;
	}

	cout << "Petla do while: " << endl;
	int k = 1;
	do
	{
		cout << k << endl;
		k++;
	} while (k <= number);
}

void task1b()
{
	int number;
	cout << "Podaj liczbe calkowita >> ";
	cin >> number;

	cout << "Petla for: " << endl;
	for (int i = number; i >= 1; i--)
	{
		cout << i << endl;
	}

	cout << "Petla while: " << endl;
	int j = number;
	while (j >= 1)
	{
		cout << j << endl;
		j--;
	}

	cout << "Petla do while: " << endl;
	int k = number;
	do
	{
		cout << k << endl;
		k--;
	} while (k >= 1);
}

void task1c()
{
	int start, stop, divisor;

	cout << "Podaj liczbe calkowita start >> ";
	cin >> start;
	cout << endl;
	cout << "Podaj liczbe calkowita stop >> ";
	cin >> stop;
	cout << endl;
	cout << "Podaj liczbe calkowita divisor >> ";
	cin >> divisor;
	cout << endl;

	while (start <= stop)
	{
		if (start % divisor == 0)
		{
			cout << start << endl;
		}
		start++;
	}
}

void task1d() {
	double basis;
	int exponent;
	cout << "Podaj podstawe >> ";
	cin >> basis;
	cout << "Podaj wykladnik >> ";
	cin >> exponent;

	int counter;          
	double result = 1.0;  

	if (exponent > 0) {
		counter = 0;
	}
	else if (exponent == 0) {
		cout << "Wynik: 1" << endl;
		return;
	}
	else {
		counter = 0;
		basis = 1 / basis; 
		exponent = -exponent;
	}

	while (true) {
		result *= basis;
		counter++;

		if (counter == exponent) {
			cout << "Wynik: " << result << endl;
			break;
		}
	}
}

bool task2()
{
	int number;

	cout << "Podaj liczbe calkowita dodatnia >> ";
	cin >> number;

	if (number <= 1) return false;
	int limit = int(sqrt(number));
	for (int d = 2; d <= limit; d++) {
		if (number % d == 0) return false;
	}
	return true;
}

int rand_int(int low, int high)
{
	static default_random_engine re{ random_device{}() };
	using Dist = uniform_int_distribution<int>;
	static Dist uid{};
	return uid(re, Dist::param_type{ low,high });
}


void task3()
{
	int licznik = 5;
	int randomNumber = rand_int(1, 100);
	cout << "Podaj liczbe 1-100 >> " << endl;

	for(int i = 1; i <= licznik; i++)
	{
		int input;
		cin >> input;
		if (input == randomNumber)
		{
			cout << "Gratulacje! Trafiles liczbe!" << endl;
			return;
		}
		else if (input < randomNumber)
		{
			cout << "Twoja liczba jest za mala." << endl;
		}
		else
		{
			cout << "Twoja liczba jest za duza." << endl;
		}
		cout << "Pozostalo prob: " << licznik - i << endl;
	}
	cout << "Liczba ktora nalezalo odgadnac to: " << randomNumber << endl;
}

void task4()
{
	vector<double> numbers;
	double number;
	char operation = 't';

	while (operation == 't')
	{
		cout << "Podaj liczbe >> ";
		cin >> number;
		numbers.push_back(number);
		cout << "Wprowadzac dalej? (t/n) >> ";
		cin >> operation;

		if (operation == 'n')
		{
			double sum = 0.0;
			for (double num : numbers)
			{
				sum += num;
			}
			double average = sum / numbers.size();

			double sumSqDiff = 0.0;
			for (double num : numbers)
			{
				sumSqDiff += (num - average) * (num - average);
			}
			double stddev = sqrt(sumSqDiff / numbers.size());

			cout << "Ilosc wprowadzonych liczb: " << numbers.size() << endl;
			cout << "Srednia wprowadzonych liczb: " << average << endl;
			cout << "Minimalna wartosc: " << *min_element(numbers.begin(), numbers.end()) << endl;
			cout << "Maksymalna wartosc: " << *max_element(numbers.begin(), numbers.end()) << endl;
			cout << "Odchylenie standardowe: " << stddev << endl;
			return;
		}
	}
}

void task5() {
	const int size = 0x10;

	cout << "   |";
	for (int i = 1; i < size; i++) {
		cout << setw(4) << hex << noshowbase << nouppercase << i;
	}
	cout << endl;
	cout << string(4 + 4 * (size - 1), '-') << endl;

	for (int row = 1; row < size; row++) {
		cout << hex << noshowbase << nouppercase << setw(2) << row << " |";
		for (int col = 1; col < size; col++) {
			int result = row * col;
			cout << setw(4) << hex << noshowbase << nouppercase << result;
		}
		cout << endl;
	}
}

int main()
{
	task1a();
	cout << "----------------------------------" << endl;
	task1b();
	cout << "----------------------------------" << endl;
	task1c();
	cout << "----------------------------------" << endl;
	task1d();
	cout << "----------------------------------" << endl;
	if (task2() == true) {
		cout << "Liczba jest pierwsza" << endl;
	} else {
		cout << "Liczba nie jest pierwsza" << endl;
	}
	cout << "----------------------------------" << endl;
	task3();
	cout << "----------------------------------" << endl;
	task4();
	cout << "----------------------------------------------------------------" << endl;
	task5();
	cout << "----------------------------------------------------------------" << endl;
	return 0;
}