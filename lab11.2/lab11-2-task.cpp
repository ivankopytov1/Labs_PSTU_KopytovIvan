#include <iostream>
#include <iomanip>
#include <cmath>
#include <locale.h>
using namespace std;

// вариант 7: x - 1 / (3 + sin(3.6x)) = 0 на отрезке [0; 0.85]
const double A = 0.0;
const double B = 0.85;
const double EPS = 0.001;
const double TOCHNO = 0.2624;

double f(double x)
{
	return x - 1.0 / (3.0 + sin(3.6 * x));
}

// первая производная
double df(double x)
{
	double denom = 3.0 + sin(3.6 * x);
	return 1.0 + (3.6 * cos(3.6 * x)) / (denom * denom);
}

// вторая производная
double d2f(double x)
{
	double s = sin(3.6 * x);
	double c = cos(3.6 * x);
	double denom = 3.0 + s;
	return (-12.96 * s * denom - 25.92 * c * c) / pow(denom, 3);
}

// для метода итераций: x = phi(x)
double phi(double x)
{
	return 1.0 / (3.0 + sin(3.6 * x));
}

void polovina()
{
	cout << "1) Метод половинного деления" << endl;
	cout << " n        a        b        x     f(x)" << endl;
	double a = A, b = B, x;
	int n = 0;
	while (b - a > EPS)
	{
		x = (a + b) / 2.0;
		n++;
		cout << setw(2) << n << setw(9) << a << setw(9) << b
			 << setw(9) << x << setw(9) << f(x) << endl;
		if (f(a) * f(x) < 0)
			b = x;
		else
			a = x;
	}
	x = (a + b) / 2.0;
	cout << "Корень x = " << x << ", шагов: " << n
		 << ", погрешность: " << fabs(x - TOCHNO) << endl << endl;
}

void nyuton()
{
	cout << "2) Метод Ньютона (касательных)" << endl;
	// f(0) < 0 и f''(0) < 0, поэтому f(0) * f''(0) > 0 — берем x0 = 0.0
	double x0 = 0.0;
	cout << "x0 = " << x0 << ", f(x0) * f''(x0) = " << f(x0) * d2f(x0) << " > 0" << endl;
	cout << " n       x0    f(x0)   f'(x0)       x1" << endl;
	double x1 = x0 - f(x0) / df(x0);
	int n = 1;
	cout << setw(2) << n << setw(9) << x0 << setw(9) << f(x0)
		 << setw(9) << df(x0) << setw(9) << x1 << endl;
	while (fabs(x1 - x0) > EPS)
	{
		x0 = x1;
		x1 = x0 - f(x0) / df(x0);
		n++;
		cout << setw(2) << n << setw(9) << x0 << setw(9) << f(x0)
			 << setw(9) << df(x0) << setw(9) << x1 << endl;
	}
	cout << "Корень x = " << x1 << ", шагов: " << n
		 << ", погрешность: " << fabs(x1 - TOCHNO) << endl << endl;
}

void iteracii()
{
	cout << "3) Метод итераций" << endl;
	// x = 1 / (3 + sin(3.6x)), |phi'(x)| < 1 на [0; 0.85], поэтому метод сходится
	double x0 = (A + B) / 2.0;
	cout << "x0 = " << x0 << endl;
	cout << " n       x0       x1" << endl;
	double x1 = phi(x0);
	int n = 1;
	cout << setw(2) << n << setw(9) << x0 << setw(9) << x1 << endl;
	while (fabs(x1 - x0) > EPS)
	{
		x0 = x1;
		x1 = phi(x0);
		n++;
		cout << setw(2) << n << setw(9) << x0 << setw(9) << x1 << endl;
	}
	cout << "Корень x = " << x1 << ", шагов: " << n
		 << ", погрешность: " << fabs(x1 - TOCHNO) << endl << endl;
}

int main()
{
	setlocale(LC_ALL, "Russian");
	cout << fixed << setprecision(4);

	cout << "Уравнение: x - 1 / (3 + sin(3.6x)) = 0" << endl;
	cout << "Отрезок [" << A << "; " << B << "], точность eps = " << EPS << endl;
	cout << "f(a) = " << f(A) << ", f(b) = " << f(B) << endl << endl;

	polovina();
	nyuton();
	iteracii();

	cout << "Точное значение корня: " << TOCHNO << endl;
	return 0;
}
