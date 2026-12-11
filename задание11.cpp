#include <iostream>

class Figure {
public:
	virtual ~Figure() = default;
	
	int sides() const { return sides_; }
	
protected:
	explicit Figure(int s) : sides_(s) {}
	
private:
	int sides_;
};

class UnknownFigure : public Figure {
public:
	UnknownFigure() : Figure(0) {}
};

class Triangle : public Figure {
public:
	Triangle() : Figure(3) {}
};

class Quadrilateral : public Figure {
public:
	Quadrilateral() : Figure(4) {}
};

int main() {
	UnknownFigure unknown;
	Triangle triangle;
	Quadrilateral quad;
	
	std::cout << "Количество сторон:\n";
	std::cout << "Фигура: " << unknown.sides() << "\n";
	std::cout << "Треугольник: " << triangle.sides() << "\n";
	std::cout << "Четырёхугольник: " << quad.sides() << "\n";
}
