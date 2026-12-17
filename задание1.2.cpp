#include <iostream>
#include <string>

class Counter {
private:
	int value;
	
public:
	Counter() : value(1) {}
	Counter(int start) : value(start) {}
	
	void increment() { ++value; }
	void decrement() { --value; }
	int getValue() const { return value; }
};

int main() {
	setlocale(LC_ALL, "Russian");
	
	std::string answer;
	std::cout << "Вы хотите указать начальное значение счётчика? Введите да или нет: ";
	std::cin >> answer;
	
	Counter counter;
	
	if (answer == "да") {
		int start;
		std::cout << "Введите начальное значение счётчика: ";
		std::cin >> start;
		counter = Counter(start);
	}
	
	char command;
	while (true) {
		std::cout << "Введите команду ('+', '-', '=' или 'x'): ";
		std::cin >> command;
		
		if (command == '+') {
			counter.increment();
		} else if (command == '-') {
			counter.decrement();
		} else if (command == '=') {
			std::cout << counter.getValue() << std::endl;
		} else if (command == 'x') {
			std::cout << "До свидания!" << std::endl;
			break;
		} else {
			std::cout << "Неизвестная команда!" << std::endl;
		}
	}
	
	return 0;
}
