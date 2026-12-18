#include <iostream>
#include <string>
#include <stdexcept>

class bad_length : public std::exception {
public:
	const char* what() const noexcept override {
		return "Вы ввели слово запретной длины!";
	}
};

int function(std::string str, int forbidden_length) {
	if (static_cast<int>(str.length()) == forbidden_length) {
		throw bad_length();
	}
	return static_cast<int>(str.length());
}

int main() {
	setlocale(LC_ALL, "Russian");
	
	int forbidden_length;
	std::cout << "Введите запретную длину: ";
	std::cin >> forbidden_length;
	
	while (true) {
		std::string word;
		std::cout << "Введите слово: ";
		std::cin >> word;
		
		try {
			int len = function(word, forbidden_length);
			std::cout << "Длина слова \"" << word << "\" равна " << len << std::endl;
		}
		catch (const bad_length& e) {
			std::cout << e.what() << " До свидания" << std::endl;
			break;
		}
	}
	
	return 0;
}
