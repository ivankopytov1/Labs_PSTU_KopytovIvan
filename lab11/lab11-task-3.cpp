#include <iostream>
#include <fstream>
#include <windows.h>
 
using namespace std;
 
// Узел для однонаправленного списка, стека и очереди
struct SNode {
    int data;
    SNode* next;
};
 
// Узел для двунаправленного списка
struct DNode {
    int data;
    DNode* prev;
    DNode* next;
};
 
// 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК
 
SNode* createSList(int n) {
    SNode *head = nullptr, *tail = nullptr;
    for (int i = 0; i < n; ++i) {
        int val;
        cout << "  Элемент [" << i << "]: ";
        cin >> val;
        SNode* node = new SNode{val, nullptr};
        if (!head) head = tail = node;
        else { tail->next = node; tail = node; }
    }
    return head;
}
 
void printSList(SNode* head, const char* title) {
    cout << title << ": ";
    if (!head) { cout << "Список пустой\n"; return; }
    for (SNode* cur = head; cur; cur = cur->next) cout << cur->data << " ";
    cout << "\n";
}
 
void pushFrontS(SNode*& head, int val) {
    head = new SNode{val, head};
}
 
void pushBackS(SNode*& head, int val) {
    SNode* node = new SNode{val, nullptr};
    if (!head) { head = node; return; }
    SNode* cur = head;
    while (cur->next) cur = cur->next;
    cur->next = node;
}
 
void insertAtS(SNode*& head, int idx, int val) {
    if (idx <= 0 || !head) { pushFrontS(head, val); return; }
    SNode* cur = head;
    for (int i = 0; i < idx - 1 && cur->next; ++i) cur = cur->next;
    cur->next = new SNode{val, cur->next};
}
 
void insertBeforeValS(SNode*& head, int target, int val) {
    if (!head) return;
    if (head->data == target) { pushFrontS(head, val); return; }
    SNode* cur = head;
    while (cur->next && cur->next->data != target) cur = cur->next;
    if (cur->next) cur->next = new SNode{val, cur->next};
    else cout << "  Элемент " << target << " не найден!\n";
}
 
void insertAfterValS(SNode* head, int target, int val) {
    SNode* cur = head;
    while (cur && cur->data != target) cur = cur->next;
    if (cur) cur->next = new SNode{val, cur->next};
    else cout << "  Элемент " << target << " не найден!\n";
}
 
void deleteKFromS(SNode*& head, int idx, int k) {
    if (!head || k <= 0) return;
    if (idx <= 0) {
        while (head && k-- > 0) { SNode* t = head; head = head->next; delete t; }
        return;
    }
    SNode* prev = head;
    for (int i = 0; i < idx - 1 && prev->next; ++i) prev = prev->next;
    while (prev->next && k-- > 0) {
        SNode* t = prev->next;
        prev->next = t->next;
        delete t;
    }
}
 
void insertKFromS(SNode*& head, int idx, int k) {
    for (int i = 0; i < k; ++i) {
        int val;
        cout << "  Введите добавляемый элемент (" << i + 1 << "/" << k << "): ";
        cin >> val;
        insertAtS(head, idx + i, val);
    }
}
 
void popFrontS(SNode*& head) {
    if (!head) return;
    SNode* t = head; head = head->next; delete t;
}
 
void insertionSortS(SNode*& head) {
    SNode* sorted = nullptr;
    while (head) {
        SNode* cur = head;
        head = head->next;
        if (!sorted || cur->data < sorted->data) {
            cur->next = sorted; sorted = cur;
        } else {
            SNode* s = sorted;
            while (s->next && s->next->data <= cur->data) s = s->next;
            cur->next = s->next; s->next = cur;
        }
    }
    head = sorted;
}
 
void saveSListToFile(SNode* head, const char* filename) {
    ofstream fout(filename);
    if (!fout.is_open()) { cout << "Ошибка открытия файла!\n"; return; }
    for (SNode* cur = head; cur; cur = cur->next) fout << cur->data << " ";
    fout.close();
}
 
void clearSList(SNode*& head) {
    while (head) { SNode* t = head; head = head->next; delete t; }
}
 
SNode* restoreSListFromFile(const char* filename) {
    ifstream fin(filename);
    if (!fin.is_open()) { cout << "Ошибка открытия файла!\n"; return nullptr; }
    SNode* head = nullptr;
    int val;
    while (fin >> val) pushBackS(head, val);
    fin.close();
    return head;
}
 
// 2. ДВУНАПРАВЛЕННЫЙ СПИСОК
 
DNode* createDList(int n) {
    DNode *head = nullptr, *tail = nullptr;
    for (int i = 0; i < n; ++i) {
        int val;
        cout << "  Элемент [" << i << "]: ";
        cin >> val;
        DNode* node = new DNode{val, tail, nullptr};
        if (!head) head = node;
        else tail->next = node;
        tail = node;
    }
    return head;
}
 
void printDList(DNode* head, const char* title) {
    cout << title << ": ";
    if (!head) { cout << "Список пустой\n"; return; }
    for (DNode* cur = head; cur; cur = cur->next) cout << cur->data << " ";
    cout << "\n";
}
 
void pushFrontD(DNode*& head, int val) {
    DNode* node = new DNode{val, nullptr, head};
    if (head) head->prev = node;
    head = node;
}
 
void pushBackD(DNode*& head, int val) {
    if (!head) { pushFrontD(head, val); return; }
    DNode* cur = head;
    while (cur->next) cur = cur->next;
    cur->next = new DNode{val, cur, nullptr};
}
 
void insertAtD(DNode*& head, int idx, int val) {
    if (idx <= 0 || !head) { pushFrontD(head, val); return; }
    DNode* cur = head;
    for (int i = 0; i < idx - 1 && cur->next; ++i) cur = cur->next;
    DNode* node = new DNode{val, cur, cur->next};
    if (cur->next) cur->next->prev = node;
    cur->next = node;
}
 
void insertBeforeValD(DNode*& head, int target, int val) {
    DNode* cur = head;
    while (cur && cur->data != target) cur = cur->next;
    if (!cur) { cout << "  Элемент " << target << " не найден!\n"; return; }
    if (!cur->prev) { pushFrontD(head, val); return; }
    DNode* node = new DNode{val, cur->prev, cur};
    cur->prev->next = node;
    cur->prev = node;
}
 
void insertAfterValD(DNode* head, int target, int val) {
    DNode* cur = head;
    while (cur && cur->data != target) cur = cur->next;
    if (!cur) { cout << "  Элемент " << target << " не найден!\n"; return; }
    DNode* node = new DNode{val, cur, cur->next};
    if (cur->next) cur->next->prev = node;
    cur->next = node;
}
 
void deleteKFromD(DNode*& head, int idx, int k) {
    if (!head || k <= 0) return;
    DNode* cur = head;
    for (int i = 0; i < idx && cur; ++i) cur = cur->next;
    while (cur && k-- > 0) {
        DNode* nxt = cur->next;
        if (cur->prev) cur->prev->next = cur->next;
        else head = cur->next;
        if (cur->next) cur->next->prev = cur->prev;
        delete cur;
        cur = nxt;
    }
}
 
void insertKFromD(DNode*& head, int idx, int k) {
    for (int i = 0; i < k; ++i) {
        int val;
        cout << "  Введите добавляемый элемент (" << i + 1 << "/" << k << "): ";
        cin >> val;
        insertAtD(head, idx + i, val);
    }
}
 
void popFrontD(DNode*& head) {
    if (!head) return;
    DNode* t = head; head = head->next;
    if (head) head->prev = nullptr;
    delete t;
}
 
void insertionSortD(DNode*& head) {
    DNode* sorted = nullptr;
    while (head) {
        DNode* cur = head;
        head = head->next;
        cur->prev = cur->next = nullptr;
        if (!sorted || cur->data < sorted->data) {
            cur->next = sorted;
            if (sorted) sorted->prev = cur;
            sorted = cur;
        } else {
            DNode* s = sorted;
            while (s->next && s->next->data <= cur->data) s = s->next;
            cur->next = s->next;
            if (s->next) s->next->prev = cur;
            s->next = cur; cur->prev = s;
        }
    }
    head = sorted;
}
 
void saveDListToFile(DNode* head, const char* filename) {
    ofstream fout(filename);
    if (!fout.is_open()) { cout << "Ошибка открытия файла!\n"; return; }
    for (DNode* cur = head; cur; cur = cur->next) fout << cur->data << " ";
    fout.close();
}
 
void clearDList(DNode*& head) {
    while (head) { DNode* t = head; head = head->next; delete t; }
}
 
DNode* restoreDListFromFile(const char* filename) {
    ifstream fin(filename);
    if (!fin.is_open()) { cout << "Ошибка открытия файла!\n"; return nullptr; }
    DNode* head = nullptr;
    int val;
    while (fin >> val) pushBackD(head, val);
    fin.close();
    return head;
}
 
// 3. СТЕК (LIFO) 
 
struct Stack {
    SNode* top = nullptr;
};
 
void pushStack(Stack& st, int val) { st.top = new SNode{val, st.top}; }
 
int popStack(Stack& st) {
    SNode* t = st.top;
    int val = t->data;
    st.top = st.top->next;
    delete t;
    return val;
}
 
bool isEmptyStack(const Stack& st) { return st.top == nullptr; }
 
void createStack(Stack& st, int n) {
    Stack tmp;
    for (int i = 0; i < n; ++i) {
        int val;
        cout << "  Элемент [" << i << "]: ";
        cin >> val;
        pushStack(tmp, val);
    }
    while (!isEmptyStack(tmp)) pushStack(st, popStack(tmp));
}
 
void printStack(Stack& st, const char* title) {
    cout << title << ": ";
    if (isEmptyStack(st)) { cout << "Стек пустой\n"; return; }
    Stack tmp;
    while (!isEmptyStack(st)) {
        int v = popStack(st);
        cout << v << " ";
        pushStack(tmp, v);
    }
    while (!isEmptyStack(tmp)) pushStack(st, popStack(tmp));
    cout << "\n";
}
 
void pushFrontStack(Stack& st, int val) { pushStack(st, val); }
 
void pushBackStack(Stack& st, int val) {
    Stack tmp;
    while (!isEmptyStack(st)) pushStack(tmp, popStack(st));
    pushStack(st, val);
    while (!isEmptyStack(tmp)) pushStack(st, popStack(tmp));
}
 
void insertAtStack(Stack& st, int idx, int val) {
    Stack tmp;
    for (int i = 0; i < idx && !isEmptyStack(st); ++i) pushStack(tmp, popStack(st));
    pushStack(st, val);
    while (!isEmptyStack(tmp)) pushStack(st, popStack(tmp));
}
 
void insertBeforeStack(Stack& st, int target, int val) {
    Stack tmp;
    while (!isEmptyStack(st) && st.top->data != target) pushStack(tmp, popStack(st));
    if (!isEmptyStack(st)) pushStack(st, val);
    else cout << "  Элемент " << target << " не найден!\n";
    while (!isEmptyStack(tmp)) pushStack(st, popStack(tmp));
}
 
void insertAfterStack(Stack& st, int target, int val) {
    Stack tmp;
    while (!isEmptyStack(st) && st.top->data != target) pushStack(tmp, popStack(st));
    if (!isEmptyStack(st)) {
        pushStack(tmp, popStack(st));
        pushStack(st, val);
    } else {
        cout << "  Элемент " << target << " не найден!\n";
    }
    while (!isEmptyStack(tmp)) pushStack(st, popStack(tmp));
}
 
void deleteKFromStack(Stack& st, int idx, int k) {
    Stack tmp;
    for (int i = 0; i < idx && !isEmptyStack(st); ++i) pushStack(tmp, popStack(st));
    while (!isEmptyStack(st) && k-- > 0) popStack(st);
    while (!isEmptyStack(tmp)) pushStack(st, popStack(tmp));
}
 
void insertKFromStack(Stack& st, int idx, int k) {
    for (int i = 0; i < k; ++i) {
        int val;
        cout << "  Введите добавляемый элемент (" << i + 1 << "/" << k << "): ";
        cin >> val;
        insertAtStack(st, idx + i, val);
    }
}
 
void insertionSortStack(Stack& st) {
    Stack sorted;
    while (!isEmptyStack(st)) {
        int cur = popStack(st);
        while (!isEmptyStack(sorted) && sorted.top->data < cur) {
            pushStack(st, popStack(sorted));
        }
        pushStack(sorted, cur);
    }
    while (!isEmptyStack(sorted)) pushStack(st, popStack(sorted));
}
 
void saveStackToFile(Stack& st, const char* filename) {
    ofstream fout(filename);
    if (!fout.is_open()) { cout << "Ошибка открытия файла!\n"; return; }
    Stack tmp;
    while (!isEmptyStack(st)) {
        int v = popStack(st);
        fout << v << " ";
        pushStack(tmp, v);
    }
    while (!isEmptyStack(tmp)) pushStack(st, popStack(tmp));
    fout.close();
}
 
void clearStack(Stack& st) {
    while (!isEmptyStack(st)) popStack(st);
}
 
void restoreStackFromFile(Stack& st, const char* filename) {
    clearStack(st);
    ifstream fin(filename);
    if (!fin.is_open()) { cout << "Ошибка открытия файла!\n"; return; }
    Stack tmp;
    int val;
    while (fin >> val) pushStack(tmp, val);
    while (!isEmptyStack(tmp)) pushStack(st, popStack(tmp));
    fin.close();
}
 
// 4. ОЧЕРЕДЬ (FIFO) 
 
struct Queue {
    SNode* head = nullptr;
    SNode* tail = nullptr;
    int size = 0;
};
 
void enqueue(Queue& q, int val) {
    SNode* node = new SNode{val, nullptr};
    if (!q.tail) q.head = q.tail = node;
    else { q.tail->next = node; q.tail = node; }
    q.size++;
}
 
int dequeue(Queue& q) {
    SNode* t = q.head;
    int val = t->data;
    q.head = q.head->next;
    if (!q.head) q.tail = nullptr;
    delete t;
    q.size--;
    return val;
}
 
void createQueue(Queue& q, int n) {
    for (int i = 0; i < n; ++i) {
        int val;
        cout << "  Элемент [" << i << "]: ";
        cin >> val;
        enqueue(q, val);
    }
}
 
void printQueue(Queue& q, const char* title) {
    cout << title << ": ";
    if (q.size == 0) { cout << "Очередь пустая\n"; return; }
    int n = q.size;
    for (int i = 0; i < n; ++i) {
        int v = dequeue(q);
        cout << v << " ";
        enqueue(q, v);
    }
    cout << "\n";
}
 
void pushFrontQueue(Queue& q, int val) {
    int n = q.size;
    enqueue(q, val);
    for (int i = 0; i < n; ++i) enqueue(q, dequeue(q));
}
 
void pushBackQueue(Queue& q, int val) { enqueue(q, val); }
 
void insertAtQueue(Queue& q, int idx, int val) {
    int n = q.size;
    if (idx < 0) idx = 0;
    if (idx > n) idx = n;
    for (int i = 0; i < idx; ++i) enqueue(q, dequeue(q));
    enqueue(q, val);
    for (int i = idx; i < n; ++i) enqueue(q, dequeue(q));
}
 
void insertBeforeQueue(Queue& q, int target, int val) {
    int n = q.size;
    bool inserted = false;
    for (int i = 0; i < n; ++i) {
        int v = dequeue(q);
        if (!inserted && v == target) {
            enqueue(q, val);
            inserted = true;
        }
        enqueue(q, v);
    }
    if (!inserted) cout << "  Элемент " << target << " не найден!\n";
}
 
void insertAfterQueue(Queue& q, int target, int val) {
    int n = q.size;
    bool inserted = false;
    for (int i = 0; i < n; ++i) {
        int v = dequeue(q);
        enqueue(q, v);
        if (!inserted && v == target) {
            enqueue(q, val);
            inserted = true;
        }
    }
    if (!inserted) cout << "  Элемент " << target << " не найден!\n";
}
 
void deleteKFromQueue(Queue& q, int idx, int k) {
    int n = q.size;
    for (int i = 0; i < n; ++i) {
        int v = dequeue(q);
        if (i < idx || i >= idx + k) enqueue(q, v);
    }
}
 
void insertKFromQueue(Queue& q, int idx, int k) {
    for (int i = 0; i < k; ++i) {
        int val;
        cout << "  Введите добавляемый элемент (" << i + 1 << "/" << k << "): ";
        cin >> val;
        insertAtQueue(q, idx + i, val);
    }
}
 
void insertionSortQueue(Queue& q) {
    int n = q.size;
    if (n <= 1) return;
    int* arr = new int[n];
    for (int i = 0; i < n; ++i) arr[i] = dequeue(q);
    for (int i = 1; i < n; ++i) {
        int key = arr[i], j = i - 1;
        while (j >= 0 && arr[j] > key) { arr[j + 1] = arr[j]; --j; }
        arr[j + 1] = key;
    }
    for (int i = 0; i < n; ++i) enqueue(q, arr[i]);
    delete[] arr;
}
 
void saveQueueToFile(Queue& q, const char* filename) {
    ofstream fout(filename);
    if (!fout.is_open()) { cout << "Ошибка открытия файла!\n"; return; }
    int n = q.size;
    for (int i = 0; i < n; ++i) {
        int v = dequeue(q);
        fout << v << " ";
        enqueue(q, v);
    }
    fout.close();
}
 
void clearQueue(Queue& q) {
    while (q.size > 0) dequeue(q);
}
 
void restoreQueueFromFile(Queue& q, const char* filename) {
    clearQueue(q);
    ifstream fin(filename);
    if (!fin.is_open()) { cout << "Ошибка открытия файла!\n"; return; }
    int val;
    while (fin >> val) enqueue(q, val);
    fin.close();
}
 
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
 
    int n, valFront, valBack, idx, valAt, target, valBefore, valAfter, delIdx, delK, insIdx, insK, valVar7;
 
    // 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК
    cout << " 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК \n";
    cout << "Введите количество элементов: ";
    cin >> n;
    SNode* sList = createSList(n);
    printSList(sList, "1.1. Исходный список");
 
    cout << "Введите значение для вставки в начало и в конец: ";
    cin >> valFront >> valBack;
    cout << "Введите индекс и значение для вставки по индексу: ";
    cin >> idx >> valAt;
    pushFrontS(sList, valFront);
    pushBackS(sList, valBack);
    insertAtS(sList, idx, valAt);
    printSList(sList, "1.2. После вставки в начало, конец и по индексу");
 
    cout << "Введите значение опорного элемента (target): ";
    cin >> target;
    cout << "Введите значение для вставки ДО и значение ПОСЛЕ него: ";
    cin >> valBefore >> valAfter;
    insertBeforeValS(sList, target, valBefore);
    insertAfterValS(sList, target, valAfter);
    printSList(sList, "1.3. После вставки до и после заданного элемента");
 
    cout << "Введите начальный индекс и количество элементов k для удаления: ";
    cin >> delIdx >> delK;
    deleteKFromS(sList, delIdx, delK);
    printSList(sList, "1.4а. После удаления k элементов");
 
    cout << "Введите начальный индекс и количество элементов k для добавления: ";
    cin >> insIdx >> insK;
    insertKFromS(sList, insIdx, insK);
    printSList(sList, "1.4б. После добавления k элементов");
 
    cout << "Вариант 7 (удаление первого и добавление в конец). Введите элемент в конец: ";
    cin >> valVar7;
    popFrontS(sList);
    pushBackS(sList, valVar7);
    printSList(sList, "1.5. После удаления первого и добавления в конец");
 
    insertionSortS(sList);
    printSList(sList, "1.6. После сортировки вставками по возрастанию");
 
    saveSListToFile(sList, "slist.txt");
    clearSList(sList);
    printSList(sList, "1.7. Записан в slist.txt и уничтожен");
 
    sList = restoreSListFromFile("slist.txt");
    printSList(sList, "1.8. Восстановлен из файла slist.txt");
 
    clearSList(sList);
    printSList(sList, "1.9. Окончательное уничтожение списка");
 
    // 2. ДВУНАПРАВЛЕННЫЙ СПИСОК
    cout << "\n 2. ДВУНАПРАВЛЕННЫЙ СПИСОК \n";
    cout << "Введите количество элементов: ";
    cin >> n;
    DNode* dList = createDList(n);
    printDList(dList, "2.1. Исходный список");
 
    cout << "Введите значение для вставки в начало и в конец: ";
    cin >> valFront >> valBack;
    cout << "Введите индекс и значение для вставки по индексу: ";
    cin >> idx >> valAt;
    pushFrontD(dList, valFront);
    pushBackD(dList, valBack);
    insertAtD(dList, idx, valAt);
    printDList(dList, "2.2. После вставки в начало, конец и по индексу");
 
    cout << "Введите значение опорного элемента (target): ";
    cin >> target;
    cout << "Введите значение для вставки ДО и значение ПОСЛЕ него: ";
    cin >> valBefore >> valAfter;
    insertBeforeValD(dList, target, valBefore);
    insertAfterValD(dList, target, valAfter);
    printDList(dList, "2.3. После вставки до и после заданного элемента");
 
    cout << "Введите начальный индекс и количество элементов k для удаления: ";
    cin >> delIdx >> delK;
    deleteKFromD(dList, delIdx, delK);
    printDList(dList, "2.4а. После удаления k элементов");
 
    cout << "Введите начальный индекс и количество элементов k для добавления: ";
    cin >> insIdx >> insK;
    insertKFromD(dList, insIdx, insK);
    printDList(dList, "2.4б. После добавления k элементов");
 
    cout << "Вариант 7 (удаление первого и добавление в конец). Введите элемент в конец: ";
    cin >> valVar7;
    popFrontD(dList);
    pushBackD(dList, valVar7);
    printDList(dList, "2.5. После удаления первого и добавления в конец");
 
    insertionSortD(dList);
    printDList(dList, "2.6. После сортировки вставками по возрастанию");
 
    saveDListToFile(dList, "dlist.txt");
    clearDList(dList);
    printDList(dList, "2.7. Записан в dlist.txt и уничтожен");
 
    dList = restoreDListFromFile("dlist.txt");
    printDList(dList, "2.8. Восстановлен из файла dlist.txt");
 
    clearDList(dList);
    printDList(dList, "2.9. Окончательное уничтожение списка");
 
    // 3. СТЕК (LIFO)
    cout << "\n 3. СТЕК (LIFO) \n";
    cout << "Введите количество элементов: ";
    cin >> n;
    Stack st;
    createStack(st, n);
    printStack(st, "3.1. Исходный стек (от вершины)");
 
    cout << "Введите значение для вставки в начало (вершина) и в конец (дно): ";
    cin >> valFront >> valBack;
    cout << "Введите индекс и значение для вставки по индексу: ";
    cin >> idx >> valAt;
    pushFrontStack(st, valFront);
    pushBackStack(st, valBack);
    insertAtStack(st, idx, valAt);
    printStack(st, "3.2. После вставки в начало, конец и по индексу");
 
    cout << "Введите значение опорного элемента (target): ";
    cin >> target;
    cout << "Введите значение для вставки ДО и значение ПОСЛЕ него: ";
    cin >> valBefore >> valAfter;
    insertBeforeStack(st, target, valBefore);
    insertAfterStack(st, target, valAfter);
    printStack(st, "3.3. После вставки до и после заданного элемента");
 
    cout << "Введите начальный индекс и количество элементов k для удаления: ";
    cin >> delIdx >> delK;
    deleteKFromStack(st, delIdx, delK);
    printStack(st, "3.4а. После удаления k элементов");
 
    cout << "Введите начальный индекс и количество элементов k для добавления: ";
    cin >> insIdx >> insK;
    insertKFromStack(st, insIdx, insK);
    printStack(st, "3.4б. После добавления k элементов");
 
    cout << "Вариант 7 (удаление первого и добавление в конец). Введите элемент в конец: ";
    cin >> valVar7;
    if (!isEmptyStack(st)) popStack(st);
    pushBackStack(st, valVar7);
    printStack(st, "3.5. После удаления первого и добавления в конец");
 
    insertionSortStack(st);
    printStack(st, "3.6. После сортировки вставками по возрастанию");
 
    saveStackToFile(st, "stack.txt");
    clearStack(st);
    printStack(st, "3.7. Записан в stack.txt и уничтожен");
 
    restoreStackFromFile(st, "stack.txt");
    printStack(st, "3.8. Восстановлен из файла stack.txt");
 
    clearStack(st);
    printStack(st, "3.9. Окончательное уничтожение стека");
 
    // 4. ОЧЕРЕДЬ (FIFO)
    cout << "\n 4. ОЧЕРЕДЬ (FIFO) \n";
    cout << "Введите количество элементов: ";
    cin >> n;
    Queue q;
    createQueue(q, n);
    printQueue(q, "4.1. Исходная очередь (от начала)");
 
    cout << "Введите значение для вставки в начало и в конец: ";
    cin >> valFront >> valBack;
    cout << "Введите индекс и значение для вставки по индексу: ";
    cin >> idx >> valAt;
    pushFrontQueue(q, valFront);
    pushBackQueue(q, valBack);
    insertAtQueue(q, idx, valAt);
    printQueue(q, "4.2. После вставки в начало, конец и по индексу");
 
    cout << "Введите значение опорного элемента (target): ";
    cin >> target;
    cout << "Введите значение для вставки ДО и значение ПОСЛЕ него: ";
    cin >> valBefore >> valAfter;
    insertBeforeQueue(q, target, valBefore);
    insertAfterQueue(q, target, valAfter);
    printQueue(q, "4.3. После вставки до и после заданного элемента");
 
    cout << "Введите начальный индекс и количество элементов k для удаления: ";
    cin >> delIdx >> delK;
    deleteKFromQueue(q, delIdx, delK);
    printQueue(q, "4.4а. После удаления k элементов");
 
    cout << "Введите начальный индекс и количество элементов k для добавления: ";
    cin >> insIdx >> insK;
    insertKFromQueue(q, insIdx, insK);
    printQueue(q, "4.4б. После добавления k элементов");
 
    cout << "Вариант 7 (удаление первого и добавление в конец). Введите элемент в конец: ";
    cin >> valVar7;
    if (q.size > 0) dequeue(q);
    pushBackQueue(q, valVar7);
    printQueue(q, "4.5. После удаления первого и добавления в конец");
 
    insertionSortQueue(q);
    printQueue(q, "4.6. После сортировки вставками по возрастанию");
 
    saveQueueToFile(q, "queue.txt");
    clearQueue(q);
    printQueue(q, "4.7. Записана в queue.txt и уничтожена");
 
    restoreQueueFromFile(q, "queue.txt");
    printQueue(q, "4.8. Восстановлена из файла queue.txt");
 
    clearQueue(q);
    printQueue(q, "4.9. Окончательное уничтожение очереди");
 
    return 0;
}
