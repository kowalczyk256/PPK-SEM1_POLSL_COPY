// Pawe³ Kowalczyk 2025 ©
#include <iostream>
#include <cmath>

using namespace std;

double task1() {
	double firstNumber;
	char operation;
	double secondNumber;
	double result;

	cout << "Kalkulator, wpisz dzialanie >> ";
	cin >> firstNumber >> operation >> secondNumber;

	switch (operation) {
		case '+':
			return result = firstNumber + secondNumber;
		case '-':
			return result = firstNumber - secondNumber;
		case '*':
			return  result = firstNumber * secondNumber;
		case '/':
			if (secondNumber == 0) {
				cout << "Nie dziel przez 0!" << endl;
				return secondNumber;
			} else {
				return result = firstNumber / secondNumber;
			};
		case '%':
			return  result = int(firstNumber) % int(secondNumber);
		default:
			cout << "Nieznana operacja!" << endl;
			return operation;
	}
}

int task2() {
	double maxPeople;
	double people;

	cout << "Rozdzielacz, podaj maksymalna liczbe osob w sali >> ";
	cin >> maxPeople;
	cout << endl;
	cout << "Podaj liczbe osob do rozdzielenia >> ";
	cin >> people;

	if (people / maxPeople > int(people / maxPeople)){
		return int(people / maxPeople) + 1;
	} else {
		return int(people / maxPeople);
	}
}

int task3() {
	double a, b, c;

	cout << "Podaj liczbe a >> ";
	cin >> a;
	cout << "Podaj liczbe b >> ";
	cin >> b;
	cout << "Podaj liczbe c >> ";
	cin >> c;

	int delta = b * b - 4 * a * c;

	if (delta < 0) {
		double realPart = -b / (2 * a);
		double imagPart = sqrt(-delta) / (2 * a);
		cout << "Pierwiastki zespolone:" << endl;
		cout << "x1 = " << realPart << " + " << imagPart << "i" << endl;
		cout << "x2 = " << realPart << " - " << imagPart << "i" << endl;
		return 0;
	} else if (delta == 0) {
		double x = -b / (2 * a);
		cout << "Jedno rozwiazanie: x1 = x2 = " << x << endl;
		return 1;
	} else {
		double x1 = (-b - sqrt(delta)) / (2 * a);
		double x2 = (-b + sqrt(delta)) / (2 * a);
		cout << "Dwa rozwiazania: x1 = " << x1 << ", x2 = " << x2 << endl;
		return 2;
	}
}

int task4() {
	double xa, ya, xo, yo, xp, yp;

	cout << "Podaj wspolrzedne A (xa ya) >> ";
	cin >> xa >> ya;
	cout << "Podaj wspolrzedne O (xo yo) >> ";
	cin >> xo >> yo;
	cout << "Podaj wspolrzedne P (xp yp) >> ";
	cin >> xp >> yp;

	double d1 = sqrt(pow(xo - xa, 2) + pow(yo - ya, 2));
	double d2 = sqrt(pow(xp - xa, 2) + pow(yp - ya, 2));

	if (d1 < d2) {
		cout << "Punkt O jest blizej punktu A" << endl;
		return 1;
	} else if (d1 == d2) {
		cout << "Punkt O i P sa w tej samej odleglosci do punktu A" << endl;
		return 0;
	} else {
		cout << "Punkt P jest blizej punktu A" << endl;
		return 2;
	}
}

int task5() {
	double a1, b1, c1, a2, b2, c2;

	cout << "Podaj wspolczynniki pierwszego rownania (a1 b1 c1) >> ";
	cin >> a1 >> b1 >> c1;
	cout << "Podaj wspolczynniki drugiego rownania (a2 b2 c2) >> ";
	cin >> a2 >> b2 >> c2;

	double W = a1 * b2 - a2 * b1;
	double Wx = c1 * b2 - c2 * b1;
	double Wy = a1 * c2 - a2 * c1;

	if (W != 0) {
		double x = Wx / W;
		double y = Wy / W;
		cout << "Rozwiazanie ukladu rownan: x = " << x << ", y = " << y << endl;

		double left1 = a1 * x + b1 * y;
		double left2 = a2 * x + b2 * y;
		cout << "Sprawdzenie rownania 1: lewa strona = " << left1 << ", prawa strona = " << c1 << endl;
		cout << "Sprawdzenie rownania 2: lewa strona = " << left2 << ", prawa strona = " << c2 << endl;

		return 1;
	}
	else {
		if (Wx == 0 && Wy == 0) {
			cout << "Rownania sa nieoznaczone, nieskonczenie wiele rozwiazan." << endl;
			return 0;
		}
		else {
			cout << "Rownania sa sprzeczne, brak rozwiazan." << endl;
			return -1;
		}
	}
}

int main() {
	/* 
		a) Program przerwa³ pracê i otrzyma³em wyj¹tek: Integer division by zero. Gdy reszta z dzielenia jest nie zerowa otrzymujemy czêœæ ca³kowit¹, gdy¿ na int wykonujemy dzielenie ca³kowite.
		b) Nie mo¿na wyznaczyæ reszty z dzielenia liczb zmiennoprzecinkowych. Podczas operowania na double wykonuj¹c dzielenie przez 0 otrzymujemy wartoœæ inf (infinity).
	*/
	cout << task1() << endl;
	cout << "-----------------------------------------------------------------" << endl;
	cout << task2() << endl;
	cout << "-----------------------------------------------------------------" << endl;
	task3();
	cout << "-----------------------------------------------------------------" << endl;
	task4();
	cout << "-----------------------------------------------------------------" << endl;
	task5();
}