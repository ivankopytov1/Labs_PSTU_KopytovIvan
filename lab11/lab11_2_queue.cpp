#include <iostream>
#include <fstream>
#include <windows.h>

using namespace std;

struct Node {
    int data;
    Node* next;
};

struct Queue {
    Node* front = nullptr;
    Node* rear = nullptr;
};

// Базовые операции очереди (FIFO)
void enqueue(Queue& q, int val) {
    Node* newNode = new Node{ val, nullptr };
    if (!q.rear) {
        q.front = q.rear = newNode;
    } else {
        q.rear->next = newNode;
        q.rear = newNode;
    }
}

int dequeue(Queue& q) {
    if (!q.front) return -1;
    Node* temp = q.front;
    int val = temp->data;
    q.front = q.front->next;
    if (!q.front) q.rear = nullptr;
    delete temp;
    return val;
}

bool isEmpty(const Queue& q) {
    return q.front == nullptr;
}

int getSize(const Queue& q) {
    int count = 0;
    Node* cur = q.front;
    while (cur) {
        count++;
        cur = cur->next;
    }
    return count;
}

// Добавление элемента в конец очереди (Вариант 7)
void addBackQueue(Queue& q, int val) {
    enqueue(q, val);
}

// 1. Функция для создания очереди (создает пустую очередь и добавляет элементы)
Queue createQueue() {
    Queue q;
    int n;
    cout << "Введите количество элементов очереди: ";
    cin >> n;
    for (int i = 0; i < n; ++i) {
        int val;
        cout << "  Элемент [" << i + 1 << "]: ";
        cin >> val;
        addBackQueue(q, val);
    }
    return q;
}

// 2. Функция для печати очереди (предусматривает вывод сообщения, если очередь пустая)
void printQueue(Queue& q) {
    if (isEmpty(q)) {
        cout << "Список пустой\n";
        return;
    }
    int sz = getSize(q);
    for (int i = 0; i < sz; ++i) {
        int val = dequeue(q);
        cout << val << " ";
        enqueue(q, val);
    }
    cout << "\n";
}

// 3. Функция для удаления первого элемента из очереди (Вариант 7)
void deleteFirstQueue(Queue& q) {
    if (isEmpty(q)) {
        cout << "Список пустой, удаление невозможно.\n";
        return;
    }
    dequeue(q);
}

// 5. Функция для записи очереди в файл
void saveToFileQueue(Queue& q, const char* filename) {
    ofstream fout(filename);
    if (!fout.is_open()) {
        cout << "Ошибка открытия файла для записи!\n";
        return;
    }
    int sz = getSize(q);
    for (int i = 0; i < sz; ++i) {
        int val = dequeue(q);
        fout << val << " ";
        enqueue(q, val);
    }
    fout.close();
}

// 6. Функция для уничтожения очереди
void destroyQueue(Queue& q) {
    while (!isEmpty(q)) {
        dequeue(q);
    }
}

// 8. Функция для восстановления очереди из файла
void restoreFromFileQueue(Queue& q, const char* filename) {
    destroyQueue(q);
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Ошибка открытия файла для чтения!\n";
        return;
    }
    int val;
    while (fin >> val) {
        addBackQueue(q, val);
    }
    fin.close();
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const char* filename = "queue_data.txt";

    // Шаг 1–2: Создание и печать очереди
    cout << " ОЧЕРЕДЬ FIFO \n";
    Queue q = createQueue();
    cout << "Сформированная очередь (от начала): ";
    printQueue(q);

    // Шаг 3–4: Изменения по варианту 7 и печать после каждого изменения
    cout << "\nУдаление первого элемента (из начала очереди)...\n";
    deleteFirstQueue(q);
    cout << "Очередь после удаления первого элемента: ";
    printQueue(q);

    int newVal;
    cout << "\nВведите элемент для добавления в конец очереди: ";
    cin >> newVal;
    addBackQueue(q, newVal);
    cout << "Очередь после добавления элемента в конец: ";
    printQueue(q);

    // Шаг 5–7: Запись в файл, уничтожение и проверка печати
    cout << "\nЗапись очереди в файл '" << filename << "' и уничтожение очереди...\n";
    saveToFileQueue(q, filename);
    destroyQueue(q);
    cout << "Проверка печати после уничтожения: ";
    printQueue(q);

    // Шаг 8–9: Восстановление очереди из файла и печать
    cout << "\nВосстановление очереди из файла '" << filename << "'...\n";
    restoreFromFileQueue(q, filename);
    cout << "Восстановленная очередь: ";
    printQueue(q);

    // Шаг 10: Уничтожение очереди
    destroyQueue(q);
    cout << "\nФинальное уничтожение очереди выполнено.\n";

    return 0;
}
