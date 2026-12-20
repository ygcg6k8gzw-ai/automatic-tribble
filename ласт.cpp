#include <iostream>
#include <string>

// ==================== Базовый класс ====================
class Figure {
protected:
    int sides_count;
    std::string name;

public:
    Figure(int sides_count, std::string name)
        : sides_count(sides_count), name(name) {}
    virtual ~Figure() = default;

    int get_sides_count() const { return sides_count; }
    std::string get_name() const { return name; }
};

// ==================== Треугольник ====================
class Triangle : public Figure {
protected:
    int a, b, c;
    int A, B, C;

public:
    Triangle(int a, int b, int c, int A, int B, int C)
        : Figure(3, "Треугольник"), a(a), b(b), c(c), A(A), B(B), C(C) {}

    int get_a() const { return a; }
    int get_b() const { return b; }
    int get_c() const { return c; }
    int get_A() const { return A; }
    int get_B() const { return B; }
    int get_C() const { return C; }
};

class RightTriangle : public Triangle {
public:
    RightTriangle(int a, int b, int c, int A, int B)
        : Triangle(a, b, c, A, B, 90) {}
};

class IsoscelesTriangle : public Triangle {
public:
    IsoscelesTriangle(int a, int b, int A, int B)
        : Triangle(a, b, a, A, B, A) {}
};

class EquilateralTriangle : public Triangle {
public:
    explicit EquilateralTriangle(int a)
        : Triangle(a, a, a, 60, 60, 60) {}
};

// ==================== Четырёхугольник ====================
class Quadrilateral : public Figure {
protected:
    int a, b, c, d;
    int A, B, C, D;

public:
    Quadrilateral(int a, int b, int c, int d,
                  int A, int B, int C, int D)
        : Figure(4, "Четырёхугольник"),
          a(a), b(b), c(c), d(d), A(A), B(B), C(C), D(D) {}

    int get_a() const { return a; }
    int get_b() const { return b; }
    int get_c() const { return c; }
    int get_d() const { return d; }
    int get_A() const { return A; }
    int get_B() const { return B; }
    int get_C() const { return C; }
    int get_D() const { return D; }
};

class Parallelogram : public Quadrilateral {
public:
    Parallelogram(int a, int b, int A, int B)
        : Quadrilateral(a, b, a, b, A, B, A, B) {}
};

class Rectangle : public Parallelogram {
public:
    Rectangle(int a, int b)
        : Parallelogram(a, b, 90, 90) {}
};

class Rhombus : public Parallelogram {
public:
    Rhombus(int a, int A, int B)
        : Parallelogram(a, a, A, B) {}
};

class Square : public Rectangle {
public:
    explicit Square(int a)
        : Rectangle(a, a) {}
};

// ==================== Вывод информации ====================
void print_info(const Figure* fig) {
    std::cout << fig->get_name() << ":" << std::endl;

    if (const auto* t = dynamic_cast<const Triangle*>(fig)) {
        std::cout << "Стороны: a=" << t->get_a() << " b=" << t->get_b()
                  << " c=" << t->get_c() << std::endl;
        std::cout << "Углы: A=" << t->get_A() << " B=" << t->get_B()
                  << " C=" << t->get_C() << std::endl;
    } else if (const auto* q = dynamic_cast<const Quadrilateral*>(fig)) {
        std::cout << "Стороны: a=" << q->get_a() << " b=" << q->get_b()
                  << " c=" << q->get_c() << " d=" << q->get_d() << std::endl;
        std::cout << "Углы: A=" << q->get_A() << " B=" << q->get_B()
                  << " C=" << q->get_C() << " D=" << q->get_D() << std::endl;
    }
    std::cout << std::endl;
}

// ==================== main ====================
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