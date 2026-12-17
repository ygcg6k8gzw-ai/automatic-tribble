#include <iostream>
#include <string>

// ==================== БАЗОВЫЙ КЛАСС ФИГУРЫ ====================
class Figure {
public:
	virtual void print_info() const = 0;
	virtual ~Figure() = default;
};

// ==================== ТРЕУГОЛЬНИК ====================
class Triangle : public Figure {
protected:
	int a, b, c;   // стороны
	int A, B, C;   // углы
	
public:
	Triangle(int a, int b, int c, int A, int B, int C)
	: a(a), b(b), c(c), A(A), B(B), C(C) {}
	
	int get_a() const { return a; }
	int get_b() const { return b; }
	int get_c() const { return c; }
	int get_A() const { return A; }
	int get_B() const { return B; }
	int get_C() const { return C; }
	
	void print_info() const override {
		std::cout << "Треугольник:" << std::endl;
		std::cout << "Стороны: a=" << a << " b=" << b << " c=" << c << std::endl;
		std::cout << "Углы: A=" << A << " B=" << B << " C=" << C << std::endl;
	}
};

// ==================== ПРЯМОУГОЛЬНЫЙ ТРЕУГОЛЬНИК ====================
class RightTriangle : public Triangle {
public:
	RightTriangle(int a, int b, int c, int A, int B)
	: Triangle(a, b, c, A, B, 90) {}
	
	void print_info() const override {
		std::cout << "Прямоугольный треугольник:" << std::endl;
		std::cout << "Стороны: a=" << a << " b=" << b << " c=" << c << std::endl;
		std::cout << "Углы: A=" << A << " B=" << B << " C=" << C << std::endl;
	}
};

// ==================== РАВНОБЕДРЕННЫЙ ТРЕУГОЛЬНИК ====================
class IsoscelesTriangle : public Triangle {
public:
	IsoscelesTriangle(int a, int b, int A, int B)
	: Triangle(a, b, a, A, B, A) {}
	
	void print_info() const override {
		std::cout << "Равнобедренный треугольник:" << std::endl;
		std::cout << "Стороны: a=" << a << " b=" << b << " c=" << c << std::endl;
		std::cout << "Углы: A=" << A << " B=" << B << " C=" << C << std::endl;
	}
};

// ==================== РАВНОСТОРОННИЙ ТРЕУГОЛЬНИК ====================
class EquilateralTriangle : public Triangle {
public:
	EquilateralTriangle(int a)
	: Triangle(a, a, a, 60, 60, 60) {}
	
	void print_info() const override {
		std::cout << "Равносторонний треугольник:" << std::endl;
		std::cout << "Стороны: a=" << a << " b=" << b << " c=" << c << std::endl;
		std::cout << "Углы: A=" << A << " B=" << B << " C=" << C << std::endl;
	}
};

// ==================== ЧЕТЫРЁХУГОЛЬНИК ====================
class Quadrilateral : public Figure {
protected:
	int a, b, c, d;   // стороны
	int A, B, C, D;   // углы
	
public:
	Quadrilateral(int a, int b, int c, int d, int A, int B, int C, int D)
	: a(a), b(b), c(c), d(d), A(A), B(B), C(C), D(D) {}
	
	int get_a() const { return a; }
	int get_b() const { return b; }
	int get_c() const { return c; }
	int get_d() const { return d; }
	int get_A() const { return A; }
	int get_B() const { return B; }
	int get_C() const { return C; }
	int get_D() const { return D; }
	
	void print_info() const override {
		std::cout << "Четырёхугольник:" << std::endl;
		std::cout << "Стороны: a=" << a << " b=" << b << " c=" << c << " d=" << d << std::endl;
		std::cout << "Углы: A=" << A << " B=" << B << " C=" << C << " D=" << D << std::endl;
	}
};

// ==================== ПРЯМОУГОЛЬНИК ====================
class Rectangle : public Quadrilateral {
public:
	Rectangle(int a, int b)
	: Quadrilateral(a, b, a, b, 90, 90, 90, 90) {}
	
	void print_info() const override {
		std::cout << "Прямоугольник:" << std::endl;
		std::cout << "Стороны: a=" << a << " b=" << b << " c=" << c << " d=" << d << std::endl;
		std::cout << "Углы: A=" << A << " B=" << B << " C=" << C << " D=" << D << std::endl;
	}
};

// ==================== КВАДРАТ ====================
class Square : public Quadrilateral {
public:
	Square(int a)
	: Quadrilateral(a, a, a, a, 90, 90, 90, 90) {}
	
	void print_info() const override {
		std::cout << "Квадрат:" << std::endl;
		std::cout << "Стороны: a=" << a << " b=" << b << " c=" << c << " d=" << d << std::endl;
		std::cout << "Углы: A=" << A << " B=" << B << " C=" << C << " D=" << D << std::endl;
	}
};

// ==================== ПАРАЛЛЕЛОГРАММ ====================
class Parallelogram : public Quadrilateral {
public:
	Parallelogram(int a, int b, int A, int B)
	: Quadrilateral(a, b, a, b, A, B, A, B) {}
	
	void print_info() const override {
		std::cout << "Параллелограмм:" << std::endl;
		std::cout << "Стороны: a=" << a << " b=" << b << " c=" << c << " d=" << d << std::endl;
		std::cout << "Углы: A=" << A << " B=" << B << " C=" << C << " D=" << D << std::endl;
	}
};

// ==================== РОМБ ====================
class Rhombus : public Quadrilateral {
public:
	Rhombus(int a, int A, int B)
	: Quadrilateral(a, a, a, a, A, B, A, B) {}
	
	void print_info() const override {
		std::cout << "Ромб:" << std::endl;
		std::cout << "Стороны: a=" << a << " b=" << b << " c=" << c << " d=" << d << std::endl;
		std::cout << "Углы: A=" << A << " B=" << B << " C=" << C << " D=" << D << std::endl;
	}
};

// ==================== ФУНКЦИЯ ВЫВОДА ====================
void print_info(const Figure* figure) {
	figure->print_info();
	std::cout << std::endl;
}

// ==================== MAIN ====================
int main() {
	setlocale(LC_ALL, "Russian");
	
	Triangle triangle(10, 20, 30, 50, 60, 70);
	RightTriangle rightTriangle(10, 20, 30, 50, 60);
	IsoscelesTriangle isoscelesTriangle(10, 20, 50, 60);
	EquilateralTriangle equilateralTriangle(30);
	
	Quadrilateral quadrilateral(10, 20, 30, 40, 50, 60, 70, 80);
	Rectangle rectangle(10, 20);
	Square square(20);
	Parallelogram parallelogram(20, 30, 30, 40);
	Rhombus rhombus(30, 30, 40);
	
	print_info(&triangle);
	print_info(&rightTriangle);
	print_info(&isoscelesTriangle);
	print_info(&equilateralTriangle);
	print_info(&quadrilateral);
	print_info(&rectangle);
	print_info(&square);
	print_info(&parallelogram);
	print_info(&rhombus);
	
	return 0;
}
