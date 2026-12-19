#include <iostream>
#include <string>
#include <cassert>
#include <stdexcept>
#include <cstdlib>

int my_gcd(int a, int b) {
    a = std::abs(a);
    b = std::abs(b);
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

class Fraction {
private:
    int num;
    int den;

    void reduce() {
        if (den == 0) {
            throw std::invalid_argument("Знаменатель не может быть равен нулю");
        }
        if (den < 0) {
            num = -num;
            den = -den;
        }
        int g = my_gcd(num, den);
        if (g != 0) {
            num /= g;
            den /= g;
        }
    }

public:
    Fraction(int n = 0, int d = 1) : num(n), den(d) {
        reduce();
    }

    std::string dump() const {
        return std::to_string(num) + "/" + std::to_string(den);
    }

    Fraction operator-() const {
        return Fraction(-num, den);
    }

    Fraction operator+(const Fraction& other) const {
        return Fraction(num * other.den + other.num * den, den * other.den);
    }

    Fraction operator-(const Fraction& other) const {
        return Fraction(num * other.den - other.num * den, den * other.den);
    }

    Fraction operator*(const Fraction& other) const {
        return Fraction(num * other.num, den * other.den);
    }

    Fraction operator/(const Fraction& other) const {
        if (other.num == 0) {
            throw std::invalid_argument("Деление на ноль");
        }
        return Fraction(num * other.den, den * other.num);
    }

    Fraction& operator++() {
        num += den;
        reduce();
        return *this;
    }

    Fraction operator++(int) {
        Fraction tmp = *this;
        ++(*this);
        return tmp;
    }

    Fraction& operator--() {
        num -= den;
        reduce();
        return *this;
    }

    Fraction operator--(int) {
        Fraction tmp = *this;
        --(*this);
        return tmp;
    }

    bool operator==(const Fraction& other) const {
        return num == other.num && den == other.den;
    }

    bool operator!=(const Fraction& other) const {
        return !(*this == other);
    }

    bool operator<(const Fraction& other) const {
        return num * other.den < other.num * den;
    }

    bool operator>(const Fraction& other) const {
        return other < *this;
    }

    bool operator<=(const Fraction& other) const {
        return !(other < *this);
    }

    bool operator>=(const Fraction& other) const {
        return !(*this < other);
    }
};

int main() {
    {
        Fraction f1(3, 4);
        Fraction f2(4, 5);
        assert(f1.dump() == "3/4");
        assert(f2.dump() == "4/5");
    }

    {
        Fraction f1(4, 3);
        Fraction f2(6, 11);
        assert(!(f1 == f2));
        assert(f1 != f2);
        assert(!(f1 < f2));
        assert(f1 > f2);
        assert(!(f1 <= f2));
        assert(f1 >= f2);
    }

    {
        Fraction f1(4, 3);
        Fraction f2(8, 6);
        assert(f1 == f2);
        assert(!(f1 != f2));
        assert(!(f1 < f2));
        assert(!(f1 > f2));
        assert(f1 <= f2);
        assert(f1 >= f2);
    }

    {
        Fraction f1(3, 4);
        Fraction f2(4, 5);
        assert((f1 + f2).dump() == "31/20");
        assert((f1 - f2).dump() == "-1/20");
        assert((f1 * f2).dump() == "3/5");
        assert((f1 / f2).dump() == "15/16");
        assert((++f1 * f2).dump() == "7/5");
        assert(f1.dump() == "7/4");
        assert((f1-- * f2).dump() == "7/5");
        assert(f1.dump() == "3/4");
    }

    {
        Fraction f1(2, 3);
        Fraction f2(-2, 3);
        assert((-f1).dump() == "-2/3");
        assert((-f2).dump() == "2/3");
        assert((-f1) == f2);
    }

    {
        Fraction f1(4, 8);
        Fraction f2(2, 4);
        Fraction f3(1, 2);
        assert(f1.dump() == "1/2");
        assert(f2.dump() == "1/2");
        assert(f3.dump() == "1/2");
        assert(f1 == f2);
        assert(f2 == f3);
    }

    {
        Fraction f1(-3, 4);
        Fraction f2(3, -4);
        Fraction f3(-3, -4);
        assert(f1.dump() == "-3/4");
        assert(f2.dump() == "-3/4");
        assert(f3.dump() == "3/4");
        assert(f1 == f2);
        assert(f1 != f3);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
