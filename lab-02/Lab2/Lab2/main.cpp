#include <iostream>;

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

int main() {
	/* 
		a) Program przerwa³ pracê i otrzyma³em wyj¹tek: Integer division by zero. Gdy reszta z dzielenia jest nie zerowa otrzymujemy czêœæ ca³kowit¹, gdy¿ na int wykonujemy dzielenie ca³kowite.
		b) Nie mo¿na wyznaczyæ reszty z dzielenia liczb zmiennoprzecinkowych. Podczas operowania na double wykonuj¹c dzielenie przez 0 otrzymujemy wartoœæ inf (infinity).
	*/
	cout << task1() << endl;
}