// Лабораторная работа 7.2. "Функции с переменным числом параметров"
// Вариант 23
#include <iostream>
#include <cmath>
#include <cstdarg>
using namespace std;

const double EPS = 1e-9;

// Макроопределение: длина стороны по координатам её концов
#define SIDE(x1, y1, x2, y2) sqrt(((x2) - (x1)) * ((x2) - (x1)) + ((y2) - (y1)) * ((y2) - (y1)))

// Функция: длина стороны по координатам её точек
double side(double x1, double y1, double x2, double y2)
{
    double dx = x2 - x1;
    double dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

// Векторное произведение (B-A) x (M-A): знак показывает, с какой стороны от AB лежит M
double cross(double ax, double ay, double bx, double by, double mx, double my)
{
    return (bx - ax) * (my - ay) - (by - ay) * (mx - ax);
}

// Функция belong: принадлежит ли точка M(x, y) треугольнику с вершинами (x1,y1), (x2,y2), (x3,y3)
// Точка на границе считается принадлежащей треугольнику
bool belong(double x, double y,
    double x1, double y1, double x2, double y2, double x3, double y3)
{
    double d1 = cross(x1, y1, x2, y2, x, y);
    double d2 = cross(x2, y2, x3, y3, x, y);
    double d3 = cross(x3, y3, x1, y1, x, y);
    bool hasNeg = (d1 < -EPS) || (d2 < -EPS) || (d3 < -EPS);
    bool hasPos = (d1 > EPS) || (d2 > EPS) || (d3 > EPS);
    return !(hasNeg && hasPos);
}

// Функция с переменным числом параметров:
// принадлежит ли точка M(x, y) выпуклому многоугольнику.
// n - число вершин (обязательный параметр, задаёт количество параметров);
// далее передаются n пар координат вершин (double x1, double y1, ..., double xn, double yn)
// в порядке обхода. Все параметры списка должны иметь тип double.
bool belongPoly(int n, double x, double y, ...)
{
    if (n < 3) return false;           // многоугольник должен иметь не менее трёх вершин
    va_list args;
    va_start(args, y);                 // начало списка переменных параметров
    double fx = va_arg(args, double);  // первая вершина (запоминаем для замыкания контура)
    double fy = va_arg(args, double);
    double px = fx, py = fy;
    bool hasNeg = false, hasPos = false;
    for (int i = 1; i <= n; i++)
    {
        double cx, cy;
        if (i < n)
        {
            cx = va_arg(args, double);
            cy = va_arg(args, double);
        }
        else
        {
            cx = fx;                   // последняя сторона: от вершины n к вершине 1
            cy = fy;
        }
        double d = cross(px, py, cx, cy, x, y);
        if (d < -EPS) hasNeg = true;
        if (d > EPS)  hasPos = true;
        px = cx;
        py = cy;
    }
    va_end(args);                      // конец работы со списком
    return !(hasNeg && hasPos);
}

int main()
{
    cout << "Длина стороны (0,0)-(3,4): функция = " << side(0, 0, 3, 4)
        << ", макрос = " << SIDE(0, 0, 3, 4) << endl;
    cout << "Длина стороны (1,1)-(4,5): функция = " << side(1, 1, 4, 5)
        << ", макрос = " << SIDE(1, 1, 4, 5) << endl;

    cout << "\nТреугольник A(0,0) B(4,0) C(0,4)" << endl;
    cout << "M(1,1): " << (belong(1, 1, 0, 0, 4, 0, 0, 4) ? "принадлежит" : "не принадлежит") << endl;
    cout << "M(2,2) на границе: " << (belong(2, 2, 0, 0, 4, 0, 0, 4) ? "принадлежит" : "не принадлежит") << endl;
    cout << "M(3,3): " << (belong(3, 3, 0, 0, 4, 0, 0, 4) ? "принадлежит" : "не принадлежит") << endl;
    cout << "M(-1,1): " << (belong(-1, 1, 0, 0, 4, 0, 0, 4) ? "принадлежит" : "не принадлежит") << endl;

    cout << "\nКвадрат (0,0) (4,0) (4,4) (0,4), n = 4" << endl;
    cout << "M(2,2): " << (belongPoly(4, 2.0, 2.0, 0.0, 0.0, 4.0, 0.0, 4.0, 4.0, 0.0, 4.0) ? "принадлежит" : "не принадлежит") << endl;
    cout << "M(5,2): " << (belongPoly(4, 5.0, 2.0, 0.0, 0.0, 4.0, 0.0, 4.0, 4.0, 0.0, 4.0) ? "принадлежит" : "не принадлежит") << endl;
    cout << "M(4,2) на границе: " << (belongPoly(4, 4.0, 2.0, 0.0, 0.0, 4.0, 0.0, 4.0, 4.0, 0.0, 4.0) ? "принадлежит" : "не принадлежит") << endl;

    cout << "\nПятиугольник (0,0) (4,0) (5,3) (2,5) (-1,3), n = 5" << endl;
    cout << "M(2,2): " << (belongPoly(5, 2.0, 2.0, 0.0, 0.0, 4.0, 0.0, 5.0, 3.0, 2.0, 5.0, -1.0, 3.0) ? "принадлежит" : "не принадлежит") << endl;
    cout << "M(5,5): " << (belongPoly(5, 5.0, 5.0, 0.0, 0.0, 4.0, 0.0, 5.0, 3.0, 2.0, 5.0, -1.0, 3.0) ? "принадлежит" : "не принадлежит") << endl;

    cout << "\nТреугольник через belongPoly, n = 3 (обход по часовой стрелке)" << endl;
    cout << "M(1,1): " << (belongPoly(3, 1.0, 1.0, 0.0, 0.0, 0.0, 4.0, 4.0, 0.0) ? "принадлежит" : "не принадлежит") << endl;
    cout << "M(3,3): " << (belongPoly(3, 3.0, 3.0, 0.0, 0.0, 0.0, 4.0, 4.0, 0.0) ? "принадлежит" : "не принадлежит") << endl;
    return 0;
}