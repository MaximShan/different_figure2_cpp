#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

class Figure {
protected:
    string name;
    int sides_count;

public:
    Figure(string n, int s) : name(n), sides_count(s) {}
    virtual void print_info() {
        cout << name <<": " << endl;
        if (check()) {
            cout << "Правильная" << endl;
        }
        else {
            cout << "Неправильная" << endl;
        }
        
        cout << "Количество сторон: " << sides_count << endl;
        cout << endl;
        
    }
    virtual bool check() {

        return true;
    }
    virtual ~Figure() = default;
};

class Triangle : public Figure {
protected:
    int _a, _b, _c;
    int _A, _B, _C;
public:
    Triangle(string n,int s, int a, int b, int c, int A, int B, int C)
        : Figure(n,s), _a(a), _b(b), _c(c), _A(A), _B(B), _C(C) {
    }

    bool check() override {
        int sum = _A + _B + _C;
        if (sides_count == 3 && sum == 180) 
            return true;
        return false;
    }

    void print_info() override {
        cout << name << ":" << endl;
        if (check()) {
            cout << "Правильная" << endl;
        }
        else {
            cout << "Неправильная" << endl;
        }
        cout << "Количество сторон: " << sides_count << endl;
        cout << "Стороны: a=" << _a << " b=" << _b << " c=" << _c << endl;
        cout << "Углы: A=" << _A << " B=" << _B << " C=" << _C << endl << endl;
    }
};

class Right_angled_triangle : public Triangle {
public:
    Right_angled_triangle(string n, int s, int a, int b, int c, int A, int B, int C)
        : Triangle(n, s, a, b, c, A, B, C) {
    }
    bool check() override {
        int sum = _A + _B + _C;
        if (sides_count == 3 && sum == 180 && (_A == 90 || _B == 90 || _C == 90))
            return true;
        return false;
    }
};

class Isosceles_triangle : public Triangle {
public:
    Isosceles_triangle(string n, int s, int a, int b, int c, int A, int B, int C)
        : Triangle(n, s, a, b, c, A, B, C) {
    }
    bool check() override {
        int sum = _A + _B + _C;
        if (sides_count == 3 && sum == 180 && 
            ((_A == _B && _a == _b) || (_B == _C && _b == _c) || (_C == _A && _c == _a)))
            return true;
        return false;
    }
};

class Equilateral_triangle : public Triangle {
public:
    Equilateral_triangle(string n, int s, int a, int b, int c, int A, int B, int C)
        : Triangle(n, s, a, b, c, A, B, C) {
    }
    bool check() override {
        int sum = _A + _B + _C;
        if (sides_count == 3 && sum == 180 && (_A == 60 && _B == 60 && _C == 60) && 
            (_a == _b && _b == _c && _c == _a))
            return true;
        return false;
    }
};

class Quadrilateral : public Figure {
protected:
    int _a, _b, _c, _d;
    int _A, _B, _C, _D;
public:
    Quadrilateral(string n, int s, int a, int b, int c, int d, int A, int B, int C, int D)
        : Figure(n, s), _a(a), _b(b), _c(c), _d(d), _A(A), _B(B), _C(C), _D(D) {
    }

    bool check() override {
        int sum = _A + _B + _C + _D;
        if (sides_count == 4 && sum == 360) 
            return true;
        return false;
    }

    virtual void print_info() override {
        cout << name << ":" << endl;
        if (check()) {
            cout << "Правильная" << endl;
        }
        else {
            cout << "Неправильная" << endl;
        }
        cout << "Количество сторон: " << sides_count << endl;
        cout << "Стороны: a=" << _a << " b=" << _b << " c=" << _c << " d=" << _d << endl;
        cout << "Углы: A=" << _A << " B=" << _B << " C=" << _C << " D=" << _D << endl << endl;
    }
};

class Rectangles : public Quadrilateral {
public:
    Rectangles(string n, int s, int a, int b, int c, int d, int A, int B, int C, int D)
        : Quadrilateral(n,s, a, b, c, d, A, B, C, D) {
    }

    bool check() override {
        int sum = _A + _B + _C + _D;
        if (sides_count == 4 && sum == 360 &&
            ( _A == 90 && _B == 90 && _C == 90 && _D == 90) && (_a == _c && _b == _d))
            return true;
        return false;
    }

};

class Square : public Quadrilateral {
public:
    Square(string n, int s, int a, int b, int c, int d, int A, int B, int C, int D)
        : Quadrilateral(n, s, a, b, c, d, A, B, C, D) {
    }

    bool check() override {
        int sum = _A + _B + _C + _D;
        if (sum == 360 && (_a == _b && _b == _c && _c == _d && _a == _d) && 
            (_A == 90 && _B == 90 && _C == 90 && _D == 90))
            return true;
        return false;
    }
};

class Parallelogram : public Quadrilateral {
public:
    Parallelogram(string n, int s, int a, int b, int c, int d, int A, int B, int C, int D)
        : Quadrilateral(n, s,  a, b, c, d, A, B, C, D) {
    }

    bool check() override {
        int sum = _A + _B + _C + _D;
        if (sides_count == 4 && sum == 360 && ((_a == _c && _A == _C && _b == _d && _B == _D)))
            return true;
        return false;
    }
};

class Rhombus : public Quadrilateral {
public:
    Rhombus(string n, int s,  int a, int b, int c, int d, int A, int B, int C, int D)
        : Quadrilateral(n, s, a, b, c, d, A, B, C, D) {
    }

    bool check() override {
        int sum = _A + _B + _C + _D;
        bool x = false;
        bool y = false;
        if (_a == _b && _b == _c && _c == _d)
            x = true;
        if (_A == _C && _B == _D)
            y = true;
        if (sides_count == 4 && sum == 360 && x == true && y == true)
           
            return true;
        return false;
    }


};


void print_info(Figure* fig) {
    fig->print_info();
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Figure figure("Фигура", 0);
    Triangle triangle("Треугольник", 3, 10, 20, 30, 50, 60, 70);
    Right_angled_triangle right_triangle("Прямоугольный треугольник",3, 10, 20, 30, 50, 60, 90);
    Isosceles_triangle isosceles_triangle("Равнобедренный треугольник",3, 10, 20, 10, 50, 60, 50);
    Equilateral_triangle equilateral_triangle("Равносторонний треугольник",3, 30, 30, 30, 60, 60, 60);

    Quadrilateral quadrilateral("Четырёхугольник",4, 10, 20, 30, 40, 50, 60, 70, 80);
    Rectangles rectangles("Прямоугольник",4, 10, 20, 10, 20, 90, 90, 90, 90);
    Square square("Квадрат",4, 20, 20, 20, 20, 90, 90, 90, 90);
    Parallelogram parallelogram("Параллелограмм",4, 20, 30, 20, 30, 30, 40, 30, 40);
    Rhombus rhombus("Ромб", 4,30, 30, 30, 30, 30, 40, 30, 40);

    Figure* figures[] = {
        &figure,
        &triangle,
        &right_triangle,
        &isosceles_triangle,
        &equilateral_triangle,
        &quadrilateral,
        &rectangles,
        &square,
        &parallelogram,
        &rhombus
    };

    for (Figure* fig : figures) {
        print_info(fig);
    }

    return EXIT_SUCCESS;
}