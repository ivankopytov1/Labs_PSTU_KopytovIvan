#include <iostream>
#include <fstream>
#include <windows.h>

using namespace std;

// ==================== 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК ====================
struct SNode {
    int data;
    SNode* next;
};

// Добавление элемента в конец однонаправленного списка (Вариант 7)
void addBackS(SNode*& head, int val) {
    SNode* newNode = new SNode{ val, nullptr };
    if (!head) {
        head = newNode;
        return;
    }
    SNode* cur = head;
    while (cur->next) {
        cur = cur->next;
    }
    cur->next = newNode;
}

// 1. Создание однонаправленного списка (создает пустой список и добавляет элементы)
SNode* createSList() {
    SNode* head = nullptr;
    int n;
    cout << "Введите количество элементов однонаправленного списка: ";
    cin >> n;
    for (int i = 0; i < n; ++i) {
        int val;
        cout << "  Элемент [" << i + 1 << "]: ";
        cin >> val;
        addBackS(head, val);
    }
    return head;
}

// 2. Печать однонаправленного списка
void printSList(SNode* head) {
    if (!head) {
        cout << "Список пустой\n";
        return;
    }
    SNode* cur = head;
    while (cur) {
        cout << cur->data << " ";
        cur = cur->next;
    }
    cout << "\n";
}

// 3. Удаление первого элемента из однонаправленного списка (Вариант 7)
void deleteFirstS(SNode*& head) {
    if (!head) {
        cout << "Список пустой, удаление невозможно.\n";
        return;
    }
    SNode* temp = head;
    head = head->next;
    delete temp;
}

// 5. Запись однонаправленного списка в файл
void saveToFileS(SNode* head, const char* filename) {
    ofstream fout(filename);
    if (!fout.is_open()) {
        cout << "Ошибка открытия файла для записи!\n";
        return;
    }
    SNode* cur = head;
    while (cur) {
        fout << cur->data << " ";
        cur = cur->next;
    }
    fout.close();
}

// 6. Уничтожение однонаправленного списка
void destroySList(SNode*& head) {
    while (head) {
        SNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// 8. Восстановление однонаправленного списка из файла
void restoreFromFileS(SNode*& head, const char* filename) {
    destroySList(head);
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Ошибка открытия файла для чтения!\n";
        return;
    }
    int val;
    while (fin >> val) {
        addBackS(head, val);
    }
    fin.close();
}

// ==================== 2. ДВУНАПРАВЛЕННЫЙ СПИСОК ====================
struct DNode {
    int data;
    DNode* prev;
    DNode* next;
};

// Добавление элемента в конец двунаправленного списка (Вариант 7)
void addBackD(DNode*& head, int val) {
    DNode* newNode = new DNode{ val, nullptr, nullptr };
    if (!head) {
        head = newNode;
        return;
    }
    DNode* cur = head;
    while (cur->next) {
        cur = cur->next;
    }
    cur->next = newNode;
    newNode->prev = cur;
}

// 1. Создание двунаправленного списка (создает пустой список и добавляет элементы)
DNode* createDList() {
    DNode* head = nullptr;
    int n;
    cout << "Введите количество элементов двунаправленного списка: ";
    cin >> n;
    for (int i = 0; i < n; ++i) {
        int val;
        cout << "  Элемент [" << i + 1 << "]: ";
        cin >> val;
        addBackD(head, val);
    }
    return head;
}

// 2. Печать двунаправленного списка
void printDList(DNode* head) {
    if (!head) {
        cout << "Список пустой\n";
        return;
    }
    DNode* cur = head;
    while (cur) {
        cout << cur->data << " ";
        cur = cur->next;
    }
    cout << "\n";
}

// 3. Удаление первого элемента из двунаправленного списка (Вариант 7)
void deleteFirstD(DNode*& head) {
    if (!head) {
        cout << "Список пустой, удаление невозможно.\n";
        return;
    }
    DNode* temp = head;
    head = head->next;
    if (head) {
        head->prev = nullptr;
    }
    delete temp;
}

// 5. Запись двунаправленного списка в файл
void saveToFileD(DNode* head, const char* filename) {
    ofstream fout(filename);
    if (!fout.is_open()) {
        cout << "Ошибка открытия файла для записи!\n";
        return;
    }
    DNode* cur = head;
    while (cur) {
        fout << cur->data << " ";
        cur = cur->next;
    }
    fout.close();
}

// 6. Уничтожение двунаправленного списка
void destroyDList(DNode*& head) {
    while (head) {
        DNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// 8. Восстановление двунаправленного списка из файла
void restoreFromFileD(DNode*& head, const char* filename) {
    destroyDList(head);
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Ошибка открытия файла для чтения!\n";
        return;
    }
    int val;
    while (fin >> val) {
        addBackD(head, val);
    }
    fin.close();
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const char* sFilename = "slist_data.txt";
    const char* dFilename = "dlist_data.txt";
    int newVal;

    //  ЧАСТЬ 1: ОДНОНАПРАВЛЕННЫЙ СПИСОК 
    cout << " 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК \n";
    SNode* sList = createSList();
    cout << "Сформированный список: ";
    printSList(sList);

    cout << "\nУдаление первого элемента...\n";
    deleteFirstS(sList);
    cout << "Список после удаления первого элемента: ";
    printSList(sList);

    cout << "\nВведите элемент для добавления в конец списка: ";
    cin >> newVal;
    addBackS(sList, newVal);
    cout << "Список после добавления элемента в конец: ";
    printSList(sList);

    cout << "\nЗапись списка в файл '" << sFilename << "' и уничтожение списка...\n";
    saveToFileS(sList, sFilename);
    destroySList(sList);
    cout << "Проверка печати после уничтожения: ";
    printSList(sList);

    cout << "\nВосстановление списка из файла '" << sFilename << "'...\n";
    restoreFromFileS(sList, sFilename);
    cout << "Восстановленный список: ";
    printSList(sList);

    destroySList(sList);
    cout << "Финальное уничтожение однонаправленного списка выполнено.\n";

    //  ЧАСТЬ 2: ДВУНАПРАВЛЕННЫЙ СПИСОК 
    cout << "\n 2. ДВУНАПРАВЛЕННЫЙ СПИСОК \n";
    DNode* dList = createDList();
    cout << "Сформированный список: ";
    printDList(dList);

    cout << "\nУдаление первого элемента...\n";
    deleteFirstD(dList);
    cout << "Список после удаления первого элемента: ";
    printDList(dList);

    cout << "\nВведите элемент для добавления в конец списка: ";
    cin >> newVal;
    addBackD(dList, newVal);
    cout << "Список после добавления элемента в конец: ";
    printDList(dList);

    cout << "\nЗапись списка в файл '" << dFilename << "' и уничтожение списка...\n";
    saveToFileD(dList, dFilename);
    destroyDList(dList);
    cout << "Проверка печати после уничтожения: ";
    printDList(dList);

    cout << "\nВосстановление списка из файла '" << dFilename << "'...\n";
    restoreFromFileD(dList, dFilename);
    cout << "Восстановленный список: ";
    printDList(dList);

    destroyDList(dList);
    cout << "Финальное уничтожение двунаправленного списка выполнено.\n";

    return 0;
}
