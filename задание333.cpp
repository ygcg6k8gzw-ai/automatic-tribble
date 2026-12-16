#include <iostream>
#include <cmath>
#include <string>
#include <vector>
#include <stdexcept>

class Figure {
public:
	virtual ~Figure() = default;
	
	int sides() const { return sides_; }
	
	virtual std::string name() const = 0;
	
	virtual bool isValid() const { return true; }
	
	virtual void printInfo() const {
		std::cout << name() << ":\n";
		std::cout << (isValid() ? "Правильная" : "Неправильная") << "\n";
		std::cout << "Количество сторон: " << sides_ << "\n";
	}
	
protected:
	explicit Figure(int s) : sides_(s) {}
	
private:
	int sides_;
};

class UnknownFigure : public Figure {
public:
	UnknownFigure() : Figure(0) {}
	
	std::string name() const override { return "Фигура"; }
};

// --- Треугольники ---

class Triangle : public Figure {
public:
	Triangle(double a, double b, double c, double A, double B, double C)
	: Figure(3), a_(a), b_(b), c_(c), A_(A), B_(B), C_(C) {}
	
	std::string name() const override { return "Треугольник"; }
	
	bool isValid() const override {
		return Figure::isValid() &&
		std::abs((A_ + B_ + C_) - 180.0) < 1e-9;
	}
	
	void printInfo() const override {
		Figure::printInfo();
		std::cout << "Стороны: a=" << a_ << " b=" << b_ << " c=" << c_ << "\n";
		std::cout << "Углы: A=" << A_ << " B=" << B_ << " C=" << C_ << "\n";
	}
	
protected:
	double a_, b_, c_;
	double A_, B_, C_;
};

class RightTriangle : public Triangle {
public:
	RightTriangle(double a, double b, double c, double A, double B, double C)
	: Triangle(a, b, c, A, B, C)
	{
		if (std::abs(C - 90.0) >= 1e-9)
			throw std::invalid_argument("RightTriangle: угол C должен быть 90°");
	}
	
	std::string name() const override { return "Прямоугольный треугольник"; }
	
	bool isValid() const override {
		return Triangle::isValid() && std::abs(C_ - 90.0) < 1e-9;
	}
};

class IsoscelesTriangle : public Triangle {
public:
	IsoscelesTriangle(double a, double b, double c, double A, double B, double C)
	: Triangle(a, b, c, A, B, C)
	{
		if (std::abs(a - c) >= 1e-9 || std::abs(A - C) >= 1e-9)
			throw std::invalid_argument("IsoscelesTriangle: a==c и A==C");
	}
	
	std::string name() const override { return "Равнобедренный треугольник"; }
	
	bool isValid() const override {
		return Triangle::isValid() &&
		std::abs(a_ - c_) < 1e-9 && std::abs(A_ - C_) < 1e-9;
	}
};

class EquilateralTriangle : public Triangle {
public:
	EquilateralTriangle(double a, double b, double c, double A, double B, double C)
	: Triangle(a, b, c, A, B, C)
	{
		if (std::abs(a - b) >= 1e-9 || std::abs(b - c) >= 1e-9 ||
			std::abs(A - 60.0) >= 1e-9 || std::abs(B - 60.0) >= 1e-9 ||
			std::abs(C - 60.0) >= 1e-9)
			throw std::invalid_argument("EquilateralTriangle: все стороны равны, все углы 60°");
	}
	
	std::string name() const override { return "Равносторонний треугольник"; }
	
	bool isValid() const override {
		return Triangle::isValid() &&
		std::abs(a_ - b_) < 1e-9 && std::abs(b_ - c_) < 1e-9 &&
		std::abs(A_ - 60.0) < 1e-9 && std::abs(B_ - 60.0) < 1e-9 &&
		std::abs(C_ - 60.0) < 1e-9;
	}
};

// --- Четырёхугольники ---

class Quadrilateral : public Figure {
public:
	Quadrilateral(double a, double b, double c, double d,
				  double A, double B, double C, double D)
	: Figure(4), a_(a), b_(b), c_(c), d_(d), A_(A), B_(B), C_(C), D_(D) {}
	
	std::string name() const override { return "Четырёхугольник"; }
	
	bool isValid() const override {
		return Figure::isValid() &&
		std::abs((A_ + B_ + C_ + D_) - 360.0) < 1e-9;
	}
	
	void printInfo() const override {
		Figure::printInfo();
		std::cout << "Стороны: a=" << a_ << " b=" << b_ << " c=" << c_ << " d=" << d_ << "\n";
		std::cout << "Углы: A=" << A_ << " B=" << B_ << " C=" << C_ << " D=" << D_ << "\n";
	}
	
protected:
	double a_, b_, c_, d_;
	double A_, B_, C_, D_;
};

class Rectangle : public Quadrilateral {
public:
	Rectangle(double a, double b, double c, double d,
			  double A, double B, double C, double D)
	: Quadrilateral(a, b, c, d, A, B, C, D)
	{
		if (std::abs(a - c) >= 1e-9 || std::abs(b - d) >= 1e-9 ||
			std::abs(A - 90.0) >= 1e-9 || std::abs(B - 90.0) >= 1e-9 ||
			std::abs(C - 90.0) >= 1e-9 || std::abs(D - 90.0) >= 1e-9)
			throw std::invalid_argument("Rectangle: a==c, b==d, все углы 90°");
	}
	
	std::string name() const override { return "Прямоугольник"; }
	
	bool isValid() const override {
		return Quadrilateral::isValid() &&
		std::abs(a_ - c_) < 1e-9 && std::abs(b_ - d_) < 1e-9 &&
		std::abs(A_ - 90.0) < 1e-9 && std::abs(B_ - 90.0) < 1e-9 &&
		std::abs(C_ - 90.0) < 1e-9 && std::abs(D_ - 90.0) < 1e-9;
	}
};

class Square : public Rectangle {
public:
	Square(double a, double b, double c, double d,
		   double A, double B, double C, double D)
	: Rectangle(a, b, c, d, A, B, C, D)
	{
		if (std::abs(a - b) >= 1e-9 || std::abs(b - c) >= 1e-9 ||
			std::abs(c - d) >= 1e-9)
			throw std::invalid_argument("Square: все стороны равны");
	}
	
	std::string name() const override { return "Квадрат"; }
	
	bool isValid() const override {
		return Rectangle::isValid() &&
		std::abs(a_ - b_) < 1e-9 && std::abs(b_ - c_) < 1e-9 &&
		std::abs(c_ - d_) < 1e-9;
	}
};

class Parallelogram : public Quadrilateral {
public:
	Parallelogram(double a, double b, double c, double d,
				  double A, double B, double C, double D)
	: Quadrilateral(a, b, c, d, A, B, C, D)
	{
		if (std::abs(a - c) >= 1e-9 || std::abs(b - d) >= 1e-9 ||
			std::abs(A - C) >= 1e-9 || std::abs(B - D) >= 1e-9)
			throw std::invalid_argument("Parallelogram: a==c, b==d, A==C, B==D");
	}
	
	std::string name() const override { return "Параллелограмм"; }
	
	bool isValid() const override {
		return Quadrilateral::isValid() &&
		std::abs(a_ - c_) < 1e-9 && std::abs(b_ - d_) < 1e-9 &&
		std::abs(A_ - C_) < 1e-9 && std::abs(B_ - D_) < 1e-9;
	}
};

class Rhombus : public Parallelogram {
public:
	Rhombus(double a, double b, double c, double d,
			double A, double B, double C, double D)
	: Parallelogram(a, b, c, d, A, B, C, D)
	{
		if (std::abs(a - b) >= 1e-9 || std::abs(b - c) >= 1e-9 ||
			std::abs(c - d) >= 1e-9)
			throw std::invalid_argument("Rhombus: все стороны равны");
	}
	
	std::string name() const override { return "Ромб"; }
	
	bool isValid() const override {
		return Parallelogram::isValid() &&
		std::abs(a_ - b_) < 1e-9 && std::abs(b_ - c_) < 1e-9 &&
		std::abs(c_ - d_) < 1e-9;
	}
};

// --- Демонстрация ---

int main() {
	std::vector<Figure*> figures;
	
	try {
		figures.push_back(new UnknownFigure());
		figures.push_back(new Triangle(10, 20, 30, 50, 60, 70));
		figures.push_back(new RightTriangle(10, 20, 30, 50, 60, 90));
		figures.push_back(new RightTriangle(10, 20, 30, 50, 40, 90));
		figures.push_back(new IsoscelesTriangle(10, 20, 10, 50, 60, 50));
		figures.push_back(new EquilateralTriangle(30, 30, 30, 60, 60, 60));
		figures.push_back(new Quadrilateral(10, 20, 30, 40, 50, 60, 70, 80));
		figures.push_back(new Rectangle(10, 20, 10, 20, 90, 90, 90, 90));
		figures.push_back(new Square(20, 20, 20, 20, 90, 90, 90, 90));
		figures.push_back(new Parallelogram(20, 30, 20, 30, 30, 40, 30, 40));
		figures.push_back(new Rhombus(30, 30, 30, 30, 30, 40, 30, 40));
	} catch (const std::invalid_argument& e) {
		std::cerr << "Ошибка создания фигуры: " << e.what() << "\n";
	}
	
	for (Figure* f : figures) {
		f->printInfo();
		std::cout << "\n";
		delete f;
	}
}
