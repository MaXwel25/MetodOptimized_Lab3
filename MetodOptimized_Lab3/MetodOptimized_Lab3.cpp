#include <iostream>
#include <cmath>
#include <vector>
#include <functional> // для работы с вызываемыми объектами

using namespace std;

class MainClass {
private:
    function<double(double, double)> f;

public:
    MainClass(const function<double(double, double)>& func) : f(func) {}

    // численное вычисление производных (через конечные разности)
    double derivative_x1(double x1, double x2, double h = 1e-8) {
        return (f(x1 + h, x2) - f(x1 - h, x2)) / (2 * h);
    }

    double derivative_x2(double x1, double x2, double h = 1e-8) {
        return (f(x1, x2 + h) - f(x1, x2 - h)) / (2 * h);
    }

    double second_derivative_x1x1(double x1, double x2, double h = 1e-8) {
        return (f(x1 + h, x2) - 2 * f(x1, x2) + f(x1 - h, x2)) / (h * h);
    }

    // для смешанной производной (вторую не вычисляем, потому что функция гладкая)
    double second_derivative_x1x2(double x1, double x2, double h = 1e-8) { 
        return (f(x1 + h, x2 + h) - f(x1 + h, x2 - h) - f(x1 - h, x2 + h) + f(x1 - h, x2 - h)) / (4 * h * h);
    }

    double second_derivative_x2x2(double x1, double x2, double h = 1e-8) {
        return (f(x1, x2 + h) - 2 * f(x1, x2) + f(x1, x2 - h)) / (h * h);
    }

    // решение системы методом простой итерации
    vector<double> solve_System() {
        double x1 = 0, x2 = 0;
        double learning_rate = 0.01;
        for (int iter = 0; iter < 100000; ++iter) {
            double grad1 = derivative_x1(x1, x2);
            double grad2 = derivative_x2(x1, x2);
            x1 -= learning_rate * grad1;
            x2 -= learning_rate * grad2;
            if (sqrt(grad1 * grad1 + grad2 * grad2) < 1e-12) { break; }
        }
        return { x1, x2 };
    }

    void main_output() {
        cout << "Функция: f(x1, x2) = x1^2 + 6x2^2 + x1x2 + x1" << endl << endl;

        // находим стационарные точки
        vector<double> point = solve_System();
        double x1 = point[0];
        double x2 = point[1];
        cout << "Стационарная точка:" << endl;
        cout << "x1 = " << x1 << endl;
        cout << "x2 = " << x2 << endl;
        cout << "f(x1, x2) = " << f(x1, x2) << endl << endl;

        // вычисляем вторые производные
        cout << "Вторые производные:" << endl;
        int f11 = second_derivative_x1x1(x1, x2);
        double f12_1 = std::ceil(second_derivative_x1x2(x1, x2));
        int f12 = f12_1;
        int f21 = f12;
        int f22 = second_derivative_x2x2(x1, x2);
        cout << "d''f/dx1^2 = " << f11 << endl;
        cout << "d''f/dx1x2 = " << f12 << endl;
        cout << "d''f/dx2x1 = " << f12 << endl;
        cout << "d''f/∂x2^2 = " << f22 << endl << endl;

        // матрица Гессе и определитель
        double det = f11 * f22 - f12 * f12;
        cout << "Матрица Гессе:" << endl;
        cout << "[" << f11 << "  " << f12 << "]" << endl;
        cout << "[" << f12 << "  " << f22 << "]" << endl;
        cout << "Определитель: " << det << endl << endl;

        // анализ достаточности условия 
        cout << "Достаточность решения:" << endl;
        if (det > 0 && f11 > 0) {
            cout << "det > 0 и f''_x1x1 > 0 -> локальный минимум" << endl;
        }
        else if (det > 0 && f11 < 0) {
            cout << "det > 0 и f''_x1x1 < 0 -> локальный максимум" << endl;
        }
        else if (det < 0) {
            cout << "det < 0 -> седловая точка" << endl;
        }
        else {
            cout << "det = 0 -> требуется дополнительное исследование" << endl;
        }
    }
};

double main_function(double x1, double x2) {
    return x1 * x1 + 6 * x2 * x2 + x1 * x2 + x1;
}

int main() {
    setlocale(LC_ALL, "ru");
    MainClass solver(main_function);
    solver.main_output();
    return 0;
}