#include <iostream>;

using namespace std;

int task1() {
	int firstNumber;
	char operation;
	int secondNumber;
	int result;
	cout << "Kalkulator, wpisz dzialanie >> ";
	cin >> firstNumber;
	cin >> operation;
	cin >> secondNumber;
	switch (operation) {
		case '+':
			return result = firstNumber + secondNumber;
			break;
		case '-':
			return result = firstNumber - secondNumber;
			break;
		case '*':
			return  result = firstNumber * secondNumber;
			break;
		case '/':
			if (secondNumber == 0) {
				cout << "Nie dziel przez 0!" << endl;
				break;
				return 0;
			}
			else {
				return result = firstNumber / secondNumber;
				break;
			};
	}
}

int main() {
	cout << task1() << endl;
}