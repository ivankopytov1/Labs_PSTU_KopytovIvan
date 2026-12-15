#include <iostream>
#include <string>
#include <cstdarg>
#include <cmath>
#include <iomanip>
#include <windows.h>

using namespace std;

// Структура для задания 1 (согласно методическим указаниям)
struct ExamInfo {
    string examName;
    int studentsCount;
    double averageScore;
};

// 1. Функция с умалчиваемыми параметрами (Печать названия экзамена, количества сдающих и среднего балла)
void printExam(string name = "Информатика", int count = 25, double avg = 4.2) {
    ExamInfo exam = { name, count, avg };
    cout << "Экзамен: " << exam.examName
         << " | Сдающих: " << exam.studentsCount
         << " | Средний балл: " << exam.averageScore << "\n";
}

// 2. Функция с переменным числом параметров (Минимальный из элементов на четных местах)
int minOnEvenPositions(int count, ...) {
    va_list args;
    va_start(args, count);

    int minVal = 0;
    bool hasEven = false;

    for (int i = 1; i <= count; ++i) {
        int val = va_arg(args, int);
        if (i % 2 == 0) { // Четное место в списке параметров (2-е, 4-е и т.д.)
            if (!hasEven || val < minVal) {
                minVal = val;
                hasEven = true;
            }
        }
    }

    va_end(args);
    return minVal;
}

// 3. Перегруженные функции (Вариант 7: сортировка массива методом простого включения для char, int, double)
void insertionSort(char arr[], int n) {
    for (int i = 1; i < n; ++i) {
        char key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void insertionSort(double arr[], int n) {
    for (int i = 1; i < n; ++i) {
        double key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// 4. Шаблон функции вместо перегруженных функций из задания 3
template <typename T>
void insertionSortTemplate(T arr[], int n) {
    for (int i = 1; i < n; ++i) {
        T key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Вспомогательная шаблонная функция вывода массива
template <typename T>
void printArray(const T arr[], int n) {
    for (int i = 0; i < n; ++i) {
        cout << arr[i] << " ";
    }
    cout << "\n";
}

// 5. Решение уравнения методом итераций с передачей функции через указатель
// Уравнение F(x) = x - 1 / (3 + sin(3.6 * x)) = 0, отрезок [0; 0.85], точный корень: 0.2624
double equationF(double x) {
    return x - 1.0 / (3.0 + sin(3.6 * x));
}

// Метод итераций: x_{n} = f(x_{n-1}), где f(x) = x - F(x)
double solveIteration(double (*func)(double), double a, double b, double eps = 0.0001) {
    double x0 = (a + b) / 2.0; // Начальное приближение из отрезка [0; 0.85]
    double x1 = x0 - func(x0);

    while (fabs(x1 - x0) >= eps) {
        x0 = x1;
        x1 = x0 - func(x0);
    }
    return x1;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "\n 1. Функция с умалчиваемыми параметрами \n";
    printExam("Программирование", 30, 4.65);  // Все параметры заданы явно
    printExam();                              // Все параметры опущены
    printExam("Математический анализ");       // Часть параметров задана явно, часть опущена
    printExam("Физика", 28);                  // Опущен последний параметр

    cout << "\n 2. Функция с переменным числом параметров \n";
    cout << "Минимум на четных местах (из 4 чисел: 15, 8, 22, 3): "
         << minOnEvenPositions(4, 15, 8, 22, 3) << "\n";
    cout << "Минимум на четных местах (из 6 чисел: 10, 40, 5, 12, 9, 7): "
         << minOnEvenPositions(6, 10, 40, 5, 12, 9, 7) << "\n";

    cout << "\n 3. Перегруженные функции (сортировка простым включением) \n";
    char cArr[] = { 'd', 'a', 'c', 'b' };
    int iArr[] = { 9, 2, 7, 1, 5 };
    double dArr[] = { 3.5, 1.2, 4.8, 0.9 };

    insertionSort(cArr, 4);
    insertionSort(iArr, 5);
    insertionSort(dArr, 4);

    cout << "char:   "; printArray(cArr, 4);
    cout << "int:    "; printArray(iArr, 5);
    cout << "double: "; printArray(dArr, 4);

    cout << "\n 4. Шаблон функции (сортировка простым включением) \n";
    char cArrT[] = { 'z', 'k', 'm', 'a' };
    int iArrT[] = { 14, 3, 8, 1, 10 };
    double dArrT[] = { 7.1, 2.4, 5.9, 0.3 };

    insertionSortTemplate(cArrT, 4);
    insertionSortTemplate(iArrT, 5);
    insertionSortTemplate(dArrT, 4);

    cout << "char (шаблон):   "; printArray(cArrT, 4);
    cout << "int (шаблон):    "; printArray(iArrT, 5);
    cout << "double (шаблон): "; printArray(dArrT, 4);

    cout << "\n 5. Метод итераций (передача функции через указатель) \n";
    double exactRoot = 0.2624;
    double foundRoot = solveIteration(equationF, 0.0, 0.85, 0.0001);

    cout << fixed << setprecision(5);
    cout << "Вычисленный корень: " << foundRoot << "\n";
    cout << "Точное значение:    " << exactRoot << "\n";
    cout << "Погрешность:        " << fabs(foundRoot - exactRoot) << "\n";

    return 0;
}
