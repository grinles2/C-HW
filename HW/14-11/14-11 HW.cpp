#include <iostream>

// 1
class Fraction {
private:
    int numerator;
    int denominator;

    int gcd(int a, int b) const {
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a < 0 ? -a : a;
    }

    void reduce() {
        if (denominator == 0) {
            denominator = 1;
        }
        int common = gcd(numerator, denominator);
        if (common > 0) {
            numerator /= common;
            denominator /= common;
        }
        if (denominator < 0) {
            numerator = -numerator;
            denominator = -denominator;
        }
    }

public:
    Fraction() {
        numerator = 0;
        denominator = 1;
    }

    explicit Fraction(int num, int den) {
        numerator = num;
        denominator = den;
        reduce();
    }

    void input() {
        std::cout << "Enter numerator: ";
        std::cin >> numerator;
        do {
            std::cout << "Enter denominator (not 0): ";
            std::cin >> denominator;
            if (denominator == 0) {
                std::cout << "Denominator cannot be zero.\n";
            }
        } while (denominator == 0);
        reduce();
    }

    void print() const {
        std::cout << numerator << "/" << denominator;
    }

    Fraction add(const Fraction& other) const {
        Fraction res;
        res.numerator = numerator * other.denominator + other.numerator * denominator;
        res.denominator = denominator * other.denominator;
        res.reduce();
        return res;
    }

    Fraction subtract(const Fraction& other) const {
        Fraction res;
        res.numerator = numerator * other.denominator - other.numerator * denominator;
        res.denominator = denominator * other.denominator;
        res.reduce();
        return res;
    }

    Fraction multiply(const Fraction& other) const {
        Fraction res;
        res.numerator = numerator * other.numerator;
        res.denominator = denominator * other.denominator;
        res.reduce();
        return res;
    }

    Fraction divide(const Fraction& other) const {
        Fraction res;
        if (other.numerator == 0) {
            std::cout << "Division by zero.\n";
            res.numerator = 0;
            res.denominator = 1;
            return res;
        }
        res.numerator = numerator * other.denominator;
        res.denominator = denominator * other.numerator;
        res.reduce();
        return res;
    }
};

int main() {
    // 1
    
    Fraction f1(1, 2);
    Fraction f2(1, 3);

    Fraction sum = f1.add(f2);
    std::cout << "Sum: ";
    sum.print();
    std::cout << '\n';

    Fraction diff = f1.subtract(f2);
    std::cout << "Difference: ";
    diff.print();
    std::cout << '\n';

    Fraction prod = f1.multiply(f2);
    std::cout << "Product: ";
    prod.print();
    std::cout << '\n';

    Fraction quot = f1.divide(f2);
    std::cout << "Quotient: ";
    quot.print();
    std::cout << '\n';
    

    return 0;
}