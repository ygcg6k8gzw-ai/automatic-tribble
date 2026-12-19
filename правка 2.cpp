#include <iostream>
#include <string>
#include <stdexcept>

// ==================== Исключение ====================
class FigureError : public std::exception {
private:
    std::string message;
public:
    explicit FigureError(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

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

    // Проверка правильности фигуры (исправлена: базовая фигура всегда валидна)
    virtual bool isValid() const { return true; }
};

// ==================== Треугольник ====================
class Triangle : public Figure {
protected:
    int a, b, c;
    int A, B, C;

public:
    Triangle(int a, int b, int c, int A, int B, int C)
        : Figure(3, "Треугольник"), a(a), b(b), c(c), A(A), B(B), C(C) {
        if (A + B + C != 180) {
            throw FigureError("сумма углов не равна 180");
        }
    }

    int get_a() const { return a; }
    int get_b() const { return b; }
    int get_c() const { return c; }
    int get_A() const { return A; }
    int get_B() const { return B; }
    int get_C() const { return C; }

    bool isValid() const override {
        return A + B + C == 180;
    }
};

// ==================== Прямоугольный треугольник ====================
class RightTriangle : public Triangle {
public:
    RightTriangle(int a, int b, int c, int A, int B)
        : Triangle(a, b, c, A, B, 90) {
        if (C != 90) {
            throw FigureError("угол C должен быть равен 90");
        }
    }

    bool isValid() const override {
        return Triangle::isValid() && C == 90;
    }
};

// ==================== Равнобедренный треугольник ====================
class IsoscelesTriangle : public Triangle {
public:
    IsoscelesTriangle(int a, int b, int A, int B)
        : Triangle(a, b, a, A, B, A) {
        if (a != c || A != C) {
            throw FigureError("стороны a и c, углы A и C должны быть равны");
        }
    }

    bool isValid() const override {
        return Triangle::isValid() && a == c && A == C;
    }
};

// ==================== Равносторонний треугольник ====================
class EquilateralTriangle : public Triangle {
public:
    EquilateralTriangle(int a)
        : Triangle(a, a, a, 60, 60, 60) {
        if (a != b || b != c || A != 60 || B != 60 || C != 60) {
            throw FigureError("все стороны равны, все углы равны 60");
        }
    }

    bool isValid() const override {
        return Triangle::isValid() && a == b && b == c &&
               A == 60 && B == 60 && C == 60;
    }
};

// ==================== Четырёхугольник ====================
class Quadrilateral : public Figure {
protected:
    int a, b, c, d;
    int A, B, C, D;

public:
    Quadrilateral(int a, int b, int c, int d, int A, int B, int C, int D)
        : Figure(4, "Четырёхугольник"),
          a(a), b(b), c(c), d(d), A(A), B(B), C(C), D(D) {
        if (A + B + C + D != 360) {
            throw FigureError("сумма углов не равна 360");
        }
    }

    int get_a() const { return a; }
    int get_b() const { return b; }
    int get_c() const { return c; }
    int get_d() const { return d; }
    int get_A() const { return A; }
    int get_B() const { return B; }
    int get_C() const { return C; }
    int get_D() const { return D; }

    bool isValid() const override {
        return A + B + C + D == 360;
    }
};

// ==================== Параллелограмм ====================
class Parallelogram : public Quadrilateral {
public:
    Parallelogram(int a, int b, int A, int B)
        : Quadrilateral(a, b, a, b, A, B, A, B) {
        if (a != c || b != d || A != C || B != D) {
            throw FigureError("стороны a,c и b,d, углы A,C и B,D должны быть попарно равны");
        }
    }

    bool isValid() const override {
        return Quadrilateral::isValid() && a == c && b == d && A == C && B == D;
    }
};

// ==================== Прямоугольник ====================
class Rectangle : public Parallelogram {
public:
    Rectangle(int a, int b)
        : Parallelogram(a, b, 90, 90) {
        if (A != 90 || B != 90 || C != 90 || D != 90) {
            throw FigureError("все углы должны быть равны 90");
        }
    }

    bool isValid() const override {
        return Parallelogram::isValid() && A == 90 && B == 90 && C == 90 && D == 90;
    }
};

// ==================== Ромб ====================
class Rhombus : public Parallelogram {
public:
    Rhombus(int a, int A, int B)
        : Parallelogram(a, a, A, B) {
        if (a != b || b != c || c != d || A != C || B != D) {
            throw FigureError("все стороны равны, углы A,C и B,D попарно равны");
        }
    }

    bool isValid() const override {
        return Parallelogram::isValid() && a == b && b == c && c == d;
    }
};

// ==================== Квадрат ====================
class Square : public Rectangle {
public:
    Square(int a)
        : Rectangle(a, a) {
        if (a != b || b != c || c != d || A != 90 || B != 90 || C != 90 || D != 90) {
            throw FigureError("все стороны равны, все углы равны 90");
        }
    }

    bool isValid() const override {
        return Rectangle::isValid() && a == b && b == c && c == d;
    }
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
    std::cout << "Правильность: " << (fig->isValid() ? "да" : "нет") << std::endl;
    std::cout << std::endl;
}

// ==================== Создание с обработкой ошибок ====================
template <typename T, typename... Args>
void create_and_print(const std::string& desc, Args... args) {
    try {
        T fig(args...);
        std::cout << desc << " создан" << std::endl;
        print_info(&fig);
    } catch (const FigureError& e) {
        std::cout << "Ошибка создания фигуры. Причина: " << e.what() << std::endl;
        std::cout << std::endl;
    }
}

// ==================== main ====================
int main() {
    // Правильные фигуры
    create_and_print<Triangle>("Треугольник (10,20,30; 50,60,70)", 10, 20, 30, 50, 60, 70);
    create_and_print<RightTriangle>("Прямоугольный треугольник (3,4,5; 30,60,90)", 3, 4, 5, 30, 60);
    create_and_print<IsoscelesTriangle>("Равнобедренный треугольник (10,20; 50,60)", 10, 20, 50, 60);
    create_and_print<EquilateralTriangle>("Равносторонний треугольник (30)", 30);

    create_and_print<Quadrilateral>("Четырёхугольник (10,20,30,40; 50,60,70,180)", 10, 20, 30, 40, 50, 60, 70, 180);
    create_and_print<Rectangle>("Прямоугольник (10,20)", 10, 20);
    create_and_print<Square>("Квадрат (20)", 20);
    create_and_print<Parallelogram>("Параллелограмм (20,30; 30,150)", 20, 30, 30, 150);
    create_and_print<Rhombus>("Ромб (30; 30,150)", 30, 30, 150);

    // Неправильные фигуры
    create_and_print<Triangle>("Треугольник (10,20,30; 50,60,60)", 10, 20, 30, 50, 60, 60);

    return 0;
}