#include <iostream>
#include <fstream>
#include <windows.h>

using namespace std;

struct Node {
    int data;
    Node* next;
};

// Базовые операции стека (LIFO)
void push(Node*& top, int val) {
    Node* newNode = new Node{ val, top };
    top = newNode;
}

int pop(Node*& top) {
    if (!top) return -1;
    Node* temp = top;
    int val = temp->data;
    top = top->next;
    delete temp;
    return val;
}

bool isEmpty(Node* top) {
    return top == nullptr;
}

// Добавление элемента в конец стека (на дно) с использованием вспомогательного стека (Вариант 7)
void addBackStack(Node*& top, int val) {
    Node* temp = nullptr;
    while (!isEmpty(top)) {
        push(temp, pop(top));
    }
    push(top, val);
    while (!isEmpty(temp)) {
        push(top, pop(temp));
    }
}

// 1. Функция для создания стека (создает пустой стек и добавляет элементы)
Node* createStack() {
    Node* top = nullptr;
    int n;
    cout << "Введите количество элементов стека: ";
    cin >> n;
    for (int i = 0; i < n; ++i) {
        int val;
        cout << "  Элемент [" << i + 1 << "]: ";
        cin >> val;
        addBackStack(top, val); // Первый введенный элемент будет первым на вершине
    }
    return top;
}

// 2. Функция для печати стека (предусматривает вывод сообщения, если стек пустой)
void printStack(Node*& top) {
    if (isEmpty(top)) {
        cout << "Список пустой\n";
        return;
    }
    Node* temp = nullptr;
    while (!isEmpty(top)) {
        int val = pop(top);
        cout << val << " ";
        push(temp, val);
    }
    cout << "\n";
    while (!isEmpty(temp)) {
        push(top, pop(temp));
    }
}

// 3. Функция для удаления первого элемента (с вершины стека) (Вариант 7)
void deleteFirstStack(Node*& top) {
    if (isEmpty(top)) {
        cout << "Список пустой, удаление невозможно.\n";
        return;
    }
    pop(top);
}

// 5. Функция для записи стека в файл
void saveToFileStack(Node*& top, const char* filename) {
    ofstream fout(filename);
    if (!fout.is_open()) {
        cout << "Ошибка открытия файла для записи!\n";
        return;
    }
    Node* temp = nullptr;
    while (!isEmpty(top)) {
        int val = pop(top);
        fout << val << " ";
        push(temp, val);
    }
    while (!isEmpty(temp)) {
        push(top, pop(temp));
    }
    fout.close();
}

// 6. Функция для уничтожения стека
void destroyStack(Node*& top) {
    while (!isEmpty(top)) {
        pop(top);
    }
}

// 8. Функция для восстановления стека из файла
void restoreFromFileStack(Node*& top, const char* filename) {
    destroyStack(top);
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Ошибка открытия файла для чтения!\n";
        return;
    }
    Node* temp = nullptr;
    int val;
    while (fin >> val) {
        push(temp, val);
    }
    while (!isEmpty(temp)) {
        push(top, pop(temp));
    }
    fin.close();
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const char* filename = "stack_data.txt";

    // Шаг 1–2: Создание и печать стека
    cout << " СТЕК LIFO \n";
    Node* st = createStack();
    cout << "Сформированный стек (от вершины): ";
    printStack(st);

    // Шаг 3–4: Изменения по варианту 7 и печать после каждого изменения
    cout << "\nУдаление первого элемента (с вершины)...\n";
    deleteFirstStack(st);
    cout << "Стек после удаления первого элемента: ";
    printStack(st);

    int newVal;
    cout << "\nВведите элемент для добавления в конец стека (на дно): ";
    cin >> newVal;
    addBackStack(st, newVal);
    cout << "Стек после добавления элемента в конец: ";
    printStack(st);

    // Шаг 5–7: Запись в файл, уничтожение и проверка печати
    cout << "\nЗапись стека в файл '" << filename << "' и уничтожение стека...\n";
    saveToFileStack(st, filename);
    destroyStack(st);
    cout << "Проверка печати после уничтожения: ";
    printStack(st);

    // Шаг 8–9: Восстановление стека из файла и печать
    cout << "\nВосстановление стека из файла '" << filename << "'...\n";
    restoreFromFileStack(st, filename);
    cout << "Восстановленный стек: ";
    printStack(st);

    // Шаг 10: Уничтожение стека
    destroyStack(st);
    cout << "\nФинальное уничтожение стека выполнено.\n";

    return 0;
}
