#include <iostream>
#include <cmath>
#include <windows.h>
#include <cstdlib>

using namespace std;

// базовий абстрактний клас
class ParametricFunction {
public:
    ParametricFunction() {}
    virtual ~ParametricFunction() {}

    // віртуальна функція для обчислення
    virtual double calculate(double x, double y) const = 0;
    virtual void print_info() const = 0;
};

// 1. лінійна функція (ax + by + c)
class LinearFunction : public ParametricFunction {
private:
    double a, b, c;
public:
    // конструктор за замовчуванням
    LinearFunction() : a(0), b(0), c(0) {}

    // конструктор з параметрами
    LinearFunction(double a_val, double b_val, double c_val) : a(a_val), b(b_val), c(c_val) {}

    // конструктор копіювання
    LinearFunction(const LinearFunction& other) : a(other.a), b(other.b), c(other.c) {}

    double calculate(double x, double y) const override {
        return a * x + b * y + c;
    }

    void print_info() const override {
        cout << "лінійна функція (" << a << "*x + " << b << "*y + " << c << ")";
    }
};

// 2. квадратична функція (ax^2 + by^2)
class QuadraticFunction : public ParametricFunction {
private:
    double a, b;
public:
    // конструктор за замовчуванням
    QuadraticFunction() : a(0), b(0) {}

    // конструктор з параметрами
    QuadraticFunction(double a_val, double b_val) : a(a_val), b(b_val) {}

    // конструктор копіювання
    QuadraticFunction(const QuadraticFunction& other) : a(other.a), b(other.b) {}

    double calculate(double x, double y) const override {
        return a * x * x + b * y * y;
    }

    void print_info() const override {
        cout << "квадратична функція (" << a << "*x^2 + " << b << "*y^2)";
    }
};

// 3. гармонічна функція (a*sin(x) + b*cos(y))
class HarmonicFunction : public ParametricFunction {
private:
    double a, b;
public:
    // конструктор за замовчуванням
    HarmonicFunction() : a(0), b(0) {}

    // конструктор з параметрами
    HarmonicFunction(double a_val, double b_val) : a(a_val), b(b_val) {}

    // конструктор копіювання
    HarmonicFunction(const HarmonicFunction& other) : a(other.a), b(other.b) {}

    double calculate(double x, double y) const override {
        return a * sin(x) + b * cos(y);
    }

    void print_info() const override {
        cout << "гармонічна функція (" << a << "*sin(x) + " << b << "*cos(y))";
    }
};

// клас-контейнер
class FunctionContainer {
private:
    ParametricFunction** list; // динамічний масив вказівників
    int count;
    int capacity;
public:
    // конструктор за замовчуванням
    FunctionContainer() {
        capacity = 10;
        count = 0;
        list = new ParametricFunction * [capacity];
    }

    // деструктор для очищення пам'яті
    ~FunctionContainer() {
        for (int i = 0; i < count; i++) {
            delete list[i];
        }
        delete[] list;
    }

    // додавання нового елемента
    void add(ParametricFunction* func) {
        if (count < capacity) {
            list[count++] = func;
        }
    }

    // обробка списку (поліморфізм)
    void process(double x, double y) const {
        cout << "--- результати для x=" << x << ", y=" << y << " ---" << endl;
        for (int i = 0; i < count; i++) {
            list[i]->print_info();
            cout << " => результат: " << list[i]->calculate(x, y) << endl;
        }
        cout << "-----------------------------------" << endl;
    }
};

int main() {
    system("color f0");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    // створюємо контейнер
    FunctionContainer container;

    // заповнюємо список динамічними об'єктами
    container.add(new LinearFunction(2.0, 3.0, 1.5));
    container.add(new QuadraticFunction(1.5, 0.5));
    container.add(new HarmonicFunction(2.0, 1.0));

    // викликаємо обробку списку
    container.process(1.0, 2.0);
    container.process(0.0, 3.14159);

    return 0;
}