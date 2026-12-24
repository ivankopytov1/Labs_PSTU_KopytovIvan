#include <iostream>
#include <fstream>
#include <windows.h>

using namespace std;

// Узел для однонаправленных структур (однонаправленный список, стек, очередь)
struct Node1 {
    int data;
    Node1* next;
};

// Узел для двунаправленного списка
struct Node2 {
    int data;
    Node2* prev;
    Node2* next;
};

// ################ 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК ################
struct SinglyList {
    Node1* head = nullptr;

    ~SinglyList() { clear(); }

    void print() const {
        if (!head) {
            cout << "список пустой\n";
            return;
        }
        for (Node1* p = head; p != nullptr; p = p->next)
            cout << p->data << " ";
        cout << "\n";
    }

    void addFirst(int x) {
        Node1* p = new Node1{x, head};
        head = p;
    }

    void addLast(int x) {
        Node1* p = new Node1{x, nullptr};
        if (!head) {
            head = p;
            return;
        }
        Node1* q = head;
        while (q->next != nullptr) q = q->next;
        q->next = p;
    }

    void addIndex(int ind, int x) {
        if (ind <= 0 || !head) {
            addFirst(x);
            return;
        }
        Node1* q = head;
        for (int i = 0; i < ind - 1 && q->next != nullptr; ++i) q = q->next;
        q->next = new Node1{x, q->next};
    }

    void addBefore(int key, int x) {
        if (!head) return;
        if (head->data == key) {
            addFirst(x);
            return;
        }
        Node1* q = head;
        while (q->next != nullptr && q->next->data != key) q = q->next;
        if (!q->next) {
            cout << "элемента " << key << " нет\n";
            return;
        }
        q->next = new Node1{x, q->next};
    }

    void addAfter(int key, int x) {
        Node1* q = head;
        while (q != nullptr && q->data != key) q = q->next;
        if (!q) {
            cout << "элемента " << key << " нет\n";
            return;
        }
        q->next = new Node1{x, q->next};
    }

    void delIndex(int ind) {
        if (!head || ind < 0) return;
        if (ind == 0) {
            Node1* t = head;
            head = head->next;
            delete t;
            return;
        }
        Node1* q = head;
        for (int i = 0; i < ind - 1 && q != nullptr; ++i) q = q->next;
        if (!q || !q->next) return;
        Node1* t = q->next;
        q->next = t->next;
        delete t;
    }

    void delFirst() {
        delIndex(0);
    }

    void delK(int ind, int k) {
        for (int i = 0; i < k; ++i) delIndex(ind);
    }

    void addK(int ind, int k, const int* a) {
        for (int i = 0; i < k; ++i) addIndex(ind + i, a[i]);
    }

    void sortInsertion() {
        Node1* res = nullptr;
        while (head != nullptr) {
            Node1* p = head;
            head = head->next;
            if (!res || p->data < res->data) {
                p->next = res;
                res = p;
            } else {
                Node1* q = res;
                while (q->next != nullptr && q->next->data <= p->data) q = q->next;
                p->next = q->next;
                q->next = p;
            }
        }
        head = res;
    }

    void clear() {
        while (head != nullptr) {
            Node1* t = head;
            head = head->next;
            delete t;
        }
    }

    void saveToFile(const char* filename) const {
        ofstream fout(filename);
        if (!fout.is_open()) {
            cout << "Ошибка открытия файла " << filename << "\n";
            return;
        }
        for (Node1* p = head; p != nullptr; p = p->next) fout << p->data << " ";
        fout.close();
    }

    void restoreFromFile(const char* filename) {
        clear();
        ifstream fin(filename);
        if (!fin.is_open()) {
            cout << "Ошибка открытия файла " << filename << "\n";
            return;
        }
        int val;
        while (fin >> val) addLast(val);
        fin.close();
    }
};

// ################ 2. ДВУНАПРАВЛЕННЫЙ СПИСОК ################
struct DoublyList {
    Node2* head = nullptr;

    ~DoublyList() { clear(); }

    void print() const {
        if (!head) {
            cout << "список пустой\n";
            return;
        }
        for (Node2* p = head; p != nullptr; p = p->next)
            cout << p->data << " ";
        cout << "\n";
    }

    void printBack() const {
        if (!head) return;
        Node2* p = head;
        while (p->next != nullptr) p = p->next;
        cout << "с конца: ";
        for (; p != nullptr; p = p->prev)
            cout << p->data << " ";
        cout << "\n";
    }

    void addFirst(int x) {
        Node2* p = new Node2{x, nullptr, head};
        if (head) head->prev = p;
        head = p;
    }

    void addLast(int x) {
        if (!head) {
            addFirst(x);
            return;
        }
        Node2* q = head;
        while (q->next != nullptr) q = q->next;
        q->next = new Node2{x, q, nullptr};
    }

    void insertAfterNode(Node2* q, int x) {
        Node2* p = new Node2{x, q, q->next};
        if (q->next) q->next->prev = p;
        q->next = p;
    }

    void addIndex(int ind, int x) {
        if (ind <= 0 || !head) {
            addFirst(x);
            return;
        }
        Node2* q = head;
        for (int i = 0; i < ind - 1 && q->next != nullptr; ++i) q = q->next;
        insertAfterNode(q, x);
    }

    void addBefore(int key, int x) {
        Node2* q = head;
        while (q != nullptr && q->data != key) q = q->next;
        if (!q) {
            cout << "элемента " << key << " нет\n";
            return;
        }
        if (!q->prev) addFirst(x);
        else insertAfterNode(q->prev, x);
    }

    void addAfter(int key, int x) {
        Node2* q = head;
        while (q != nullptr && q->data != key) q = q->next;
        if (!q) {
            cout << "элемента " << key << " нет\n";
            return;
        }
        insertAfterNode(q, x);
    }

    void delIndex(int ind) {
        if (!head || ind < 0) return;
        Node2* q = head;
        for (int i = 0; i < ind && q != nullptr; ++i) q = q->next;
        if (!q) return;
        if (q->prev) q->prev->next = q->next;
        else head = q->next;
        if (q->next) q->next->prev = q->prev;
        delete q;
    }

    void delFirst() {
        delIndex(0);
    }

    void delK(int ind, int k) {
        for (int i = 0; i < k; ++i) delIndex(ind);
    }

    void addK(int ind, int k, const int* a) {
        for (int i = 0; i < k; ++i) addIndex(ind + i, a[i]);
    }

    void sortInsertion() {
        if (!head) return;
        for (Node2* p = head->next; p != nullptr; p = p->next) {
            int x = p->data;
            Node2* q = p->prev;
            while (q != nullptr && q->data > x) {
                q->next->data = q->data;
                q = q->prev;
            }
            if (!q) head->data = x;
            else q->next->data = x;
        }
    }

    void clear() {
        while (head != nullptr) {
            Node2* t = head;
            head = head->next;
            delete t;
        }
    }

    void saveToFile(const char* filename) const {
        ofstream fout(filename);
        if (!fout.is_open()) {
            cout << "Ошибка открытия файла " << filename << "\n";
            return;
        }
        for (Node2* p = head; p != nullptr; p = p->next) fout << p->data << " ";
        fout.close();
    }

    void restoreFromFile(const char* filename) {
        clear();
        ifstream fin(filename);
        if (!fin.is_open()) {
            cout << "Ошибка открытия файла " << filename << "\n";
            return;
        }
        int val;
        while (fin >> val) addLast(val);
        fin.close();
    }
};

// 3. СТЕК (LIFO) 
struct Stack {
    Node1* top = nullptr;

    ~Stack() { clear(); }

    bool isEmpty() const { return top == nullptr; }

    void push(int x) {
        top = new Node1{x, top};
    }

    int pop() {
        Node1* t = top;
        int x = t->data;
        top = top->next;
        delete t;
        return x;
    }

    void print() const {
        if (!top) {
            cout << "стек пустой\n";
            return;
        }
        for (Node1* p = top; p != nullptr; p = p->next)
            cout << p->data << " ";
        cout << "\n";
    }

    void moveBack(Stack& tmp) {
        while (!tmp.isEmpty()) push(tmp.pop());
    }

    void addFirst(int x) { push(x); }

    void addLast(int x) {
        Stack tmp;
        while (!isEmpty()) tmp.push(pop());
        push(x);
        moveBack(tmp);
    }

    void addIndex(int ind, int x) {
        Stack tmp;
        for (int i = 0; i < ind && !isEmpty(); ++i) tmp.push(pop());
        push(x);
        moveBack(tmp);
    }

    void addBefore(int key, int x) {
        Stack tmp;
        while (!isEmpty() && top->data != key) tmp.push(pop());
        if (isEmpty()) cout << "элемента " << key << " нет\n";
        else push(x);
        moveBack(tmp);
    }

    void addAfter(int key, int x) {
        Stack tmp;
        while (!isEmpty() && top->data != key) tmp.push(pop());
        if (isEmpty()) cout << "элемента " << key << " нет\n";
        else {
            tmp.push(pop());
            push(x);
        }
        moveBack(tmp);
    }

    void delFirst() {
        if (!isEmpty()) pop();
    }

    void delK(int ind, int k) {
        Stack tmp;
        for (int i = 0; i < ind && !isEmpty(); ++i) tmp.push(pop());
        for (int i = 0; i < k && !isEmpty(); ++i) pop();
        moveBack(tmp);
    }

    void addK(int ind, int k, const int* a) {
        Stack tmp;
        for (int i = 0; i < ind && !isEmpty(); ++i) tmp.push(pop());
        for (int i = k - 1; i >= 0; --i) push(a[i]);
        moveBack(tmp);
    }

    void sortInsertion() {
        Stack tmp;
        while (!isEmpty()) {
            int x = pop();
            while (!tmp.isEmpty() && tmp.top->data > x) push(tmp.pop());
            tmp.push(x);
        }
        moveBack(tmp);
    }

    void clear() {
        while (!isEmpty()) pop();
    }

    void saveToFile(const char* filename) {
        ofstream fout(filename);
        if (!fout.is_open()) {
            cout << "Ошибка открытия файла " << filename << "\n";
            return;
        }
        Stack tmp;
        while (!isEmpty()) {
            int v = pop();
            fout << v << " ";
            tmp.push(v);
        }
        moveBack(tmp);
        fout.close();
    }

    void restoreFromFile(const char* filename) {
        clear();
        ifstream fin(filename);
        if (!fin.is_open()) {
            cout << "Ошибка открытия файла " << filename << "\n";
            return;
        }
        Stack tmp;
        int val;
        while (fin >> val) tmp.push(val);
        moveBack(tmp);
        fin.close();
    }
};

// 4. ОЧЕРЕДЬ (FIFO) 
struct Queue {
    Node1* head = nullptr;
    Node1* tail = nullptr;
    int size = 0;

    ~Queue() { clear(); }

    void push(int x) {
        Node1* p = new Node1{x, nullptr};
        if (!tail) head = p;
        else tail->next = p;
        tail = p;
        size++;
    }

    int pop() {
        Node1* t = head;
        int x = t->data;
        head = t->next;
        if (!head) tail = nullptr;
        delete t;
        size--;
        return x;
    }

    void print() const {
        if (!head) {
            cout << "очередь пустая\n";
            return;
        }
        for (Node1* p = head; p != nullptr; p = p->next)
            cout << p->data << " ";
        cout << "\n";
    }

    void addIndex(int ind, int x) {
        int n = size;
        for (int i = 0; i < n; ++i) {
            if (i == ind) push(x);
            push(pop());
        }
        if (ind >= n) push(x);
    }

    void addFirst(int x) { addIndex(0, x); }

    void addLast(int x) { push(x); }

    void addBefore(int key, int x) {
        int n = size;
        bool f = false;
        for (int i = 0; i < n; ++i) {
            int y = pop();
            if (y == key && !f) {
                push(x);
                f = true;
            }
            push(y);
        }
        if (!f) cout << "элемента " << key << " нет\n";
    }

    void addAfter(int key, int x) {
        int n = size;
        bool f = false;
        for (int i = 0; i < n; ++i) {
            int y = pop();
            push(y);
            if (y == key && !f) {
                push(x);
                f = true;
            }
        }
        if (!f) cout << "элемента " << key << " нет\n";
    }

    void delFirst() {
        if (size > 0) pop();
    }

    void delK(int ind, int k) {
        int n = size;
        for (int i = 0; i < n; ++i) {
            int y = pop();
            if (i < ind || i >= ind + k) push(y);
        }
    }

    void addK(int ind, int k, const int* a) {
        int n = size;
        for (int i = 0; i < n; ++i) {
            if (i == ind)
                for (int j = 0; j < k; ++j) push(a[j]);
            push(pop());
        }
        if (ind >= n)
            for (int j = 0; j < k; ++j) push(a[j]);
    }

    void sortInsertion() {
        Queue res;
        while (size > 0) {
            int x = pop();
            int n = res.size;
            bool f = false;
            for (int i = 0; i < n; ++i) {
                int y = res.pop();
                if (!f && y > x) {
                    res.push(x);
                    f = true;
                }
                res.push(y);
            }
            if (!f) res.push(x);
        }
        while (res.size > 0) push(res.pop());
    }

    void clear() {
        while (size > 0) pop();
    }

    void saveToFile(const char* filename) {
        ofstream fout(filename);
        if (!fout.is_open()) {
            cout << "Ошибка открытия файла " << filename << "\n";
            return;
        }
        int n = size;
        for (int i = 0; i < n; ++i) {
            int v = pop();
            fout << v << " ";
            push(v);
        }
        fout.close();
    }

    void restoreFromFile(const char* filename) {
        clear();
        ifstream fin(filename);
        if (!fin.is_open()) {
            cout << "Ошибка открытия файла " << filename << "\n";
            return;
        }
        int val;
        while (fin >> val) push(val);
        fin.close();
    }
};

// ДЕМОНСТРАЦИЯ РАБОТЫ СТРУКТУР 

void listRun(int n, const int* a, int x, int ind, int key, int k, const int* b, int var7Val) {
    cout << "\n 1.1. Однонаправленный список \n";
    SinglyList l1;
    for (int i = 0; i < n; ++i) l1.addLast(a[i]);
    cout << "создан: "; l1.print();
    l1.addFirst(x); cout << "добавили " << x << " в начало: "; l1.print();
    l1.addLast(x); cout << "добавили " << x << " в конец: "; l1.print();
    l1.addIndex(ind, x); cout << "добавили " << x << " по индексу " << ind << ": "; l1.print();
    l1.addBefore(key, x); cout << "добавили " << x << " перед " << key << ": "; l1.print();
    l1.addAfter(key, x); cout << "добавили " << x << " после " << key << ": "; l1.print();
    l1.delK(ind, k); cout << "удалили " << k << " эл. с индекса " << ind << ": "; l1.print();
    l1.addK(ind, k, b); cout << "добавили " << k << " эл. с индекса " << ind << ": "; l1.print();
    l1.delFirst(); l1.addLast(var7Val);
    cout << "вариант 7 (удалили первый, добавили " << var7Val << " в конец): "; l1.print();
    l1.sortInsertion(); cout << "после сортировки: "; l1.print();
    l1.saveToFile("slist.txt"); l1.clear();
    cout << "записан в slist.txt и уничтожен: "; l1.print();
    l1.restoreFromFile("slist.txt");
    cout << "восстановлен из файла: "; l1.print();
    l1.clear(); cout << "окончательное удаление: "; l1.print();

    cout << "\n 1.2. Двунаправленный список \n";
    DoublyList l2;
    for (int i = 0; i < n; ++i) l2.addLast(a[i]);
    cout << "создан: "; l2.print();
    l2.addFirst(x); cout << "добавили " << x << " в начало: "; l2.print();
    l2.addLast(x); cout << "добавили " << x << " в конец: "; l2.print();
    l2.addIndex(ind, x); cout << "добавили " << x << " по индексу " << ind << ": "; l2.print();
    l2.addBefore(key, x); cout << "добавили " << x << " перед " << key << ": "; l2.print();
    l2.addAfter(key, x); cout << "добавили " << x << " после " << key << ": "; l2.print();
    l2.delK(ind, k); cout << "удалили " << k << " эл. с индекса " << ind << ": "; l2.print();
    l2.addK(ind, k, b); cout << "добавили " << k << " эл. с индекса " << ind << ": "; l2.print();
    l2.delFirst(); l2.addLast(var7Val);
    cout << "вариант 7 (удалили первый, добавили " << var7Val << " в конец): "; l2.print();
    l2.sortInsertion(); cout << "после сортировки: "; l2.print();
    l2.printBack();
    l2.saveToFile("dlist.txt"); l2.clear();
    cout << "записан в dlist.txt и уничтожен: "; l2.print();
    l2.restoreFromFile("dlist.txt");
    cout << "восстановлен из файла: "; l2.print();
    l2.clear(); cout << "окончательное удаление: "; l2.print();
}

void stackRun(int n, const int* a, int x, int ind, int key, int k, const int* b, int var7Val) {
    cout << "\n 2. Стек (с вершины) \n";
    Stack st;
    for (int i = n - 1; i >= 0; --i) st.push(a[i]);
    cout << "создан: "; st.print();
    st.addFirst(x); cout << "добавили " << x << " в начало: "; st.print();
    st.addLast(x); cout << "добавили " << x << " в конец: "; st.print();
    st.addIndex(ind, x); cout << "добавили " << x << " по индексу " << ind << ": "; st.print();
    st.addBefore(key, x); cout << "добавили " << x << " перед " << key << ": "; st.print();
    st.addAfter(key, x); cout << "добавили " << x << " после " << key << ": "; st.print();
    st.delK(ind, k); cout << "удалили " << k << " эл. с индекса " << ind << ": "; st.print();
    st.addK(ind, k, b); cout << "добавили " << k << " эл. с индекса " << ind << ": "; st.print();
    st.delFirst(); st.addLast(var7Val);
    cout << "вариант 7 (удалили первый, добавили " << var7Val << " в конец): "; st.print();
    st.sortInsertion(); cout << "после сортировки: "; st.print();
    st.saveToFile("stack.txt"); st.clear();
    cout << "записан в stack.txt и уничтожен: "; st.print();
    st.restoreFromFile("stack.txt");
    cout << "восстановлен из файла: "; st.print();
    st.clear(); cout << "окончательное удаление: "; st.print();
}

void queueRun(int n, const int* a, int x, int ind, int key, int k, const int* b, int var7Val) {
    cout << "\n 3. Очередь (с головы) \n";
    Queue q;
    for (int i = 0; i < n; ++i) q.push(a[i]);
    cout << "создана: "; q.print();
    q.addFirst(x); cout << "добавили " << x << " в начало: "; q.print();
    q.addLast(x); cout << "добавили " << x << " в конец: "; q.print();
    q.addIndex(ind, x); cout << "добавили " << x << " по индексу " << ind << ": "; q.print();
    q.addBefore(key, x); cout << "добавили " << x << " перед " << key << ": "; q.print();
    q.addAfter(key, x); cout << "добавили " << x << " после " << key << ": "; q.print();
    q.delK(ind, k); cout << "удалили " << k << " эл. с индекса " << ind << ": "; q.print();
    q.addK(ind, k, b); cout << "добавили " << k << " эл. с индекса " << ind << ": "; q.print();
    q.delFirst(); q.addLast(var7Val);
    cout << "вариант 7 (удалили первый, добавили " << var7Val << " в конец): "; q.print();
    q.sortInsertion(); cout << "после сортировки: "; q.print();
    q.saveToFile("queue.txt"); q.clear();
    cout << "записана в queue.txt и уничтожена: "; q.print();
    q.restoreFromFile("queue.txt");
    cout << "восстановлена из файла: "; q.print();
    q.clear(); cout << "окончательное удаление: "; q.print();
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n;
    cout << "Количество элементов: ";
    cin >> n;
    int* a = new int[n];
    cout << "Элементы: ";
    for (int i = 0; i < n; ++i) cin >> a[i];

    int x, ind, key, k, var7Val;
    cout << "Новый элемент для вставки (в начало, конец, по индексу, до/после): ";
    cin >> x;
    cout << "Индекс для вставки и удаления: ";
    cin >> ind;
    cout << "Заданный элемент (key): ";
    cin >> key;
    cout << "Количество элементов k: ";
    cin >> k;
    int* b = new int[k];
    cout << "k элементов для добавления: ";
    for (int i = 0; i < k; ++i) cin >> b[i];
    cout << "Элемент для добавления в конец (Вариант 7): ";
    cin >> var7Val;

    cout << "\n СПИСКИ \n";
    listRun(n, a, x, ind, key, k, b, var7Val);
    cout << "\n СТЕК \n";
    stackRun(n, a, x, ind, key, k, b, var7Val);
    cout << "\n ОЧЕРЕДЬ \n";
    queueRun(n, a, x, ind, key, k, b, var7Val);

    delete[] a;
    delete[] b;
    return 0;
}
