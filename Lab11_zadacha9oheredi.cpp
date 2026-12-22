#include <iostream>
#include <cstring>

using namespace std;

struct QueueNode {
    char* key;
    QueueNode* next;
};

struct Queue {
    QueueNode* front = nullptr;
    QueueNode* rear = nullptr;
};

void enqueue(Queue& q, const char* str) {
    QueueNode* newNode = new QueueNode;
    newNode->key = new char[strlen(str) + 1];
    strcpy(newNode->key, str);
    newNode->next = nullptr;

    if (!q.rear) {
        q.front = q.rear = newNode;
    } else {
        q.rear->next = newNode;
        q.rear = newNode;
    }
}

char* dequeue(Queue& q) {
    if (!q.front) return nullptr;
    QueueNode* temp = q.front;
    char* str = temp->key;
    q.front = q.front->next;
    if (!q.front) q.rear = nullptr;
    delete temp;
    return str;
}

bool contains(Queue& q, const char* str) {
    QueueNode* curr = q.front;
    while (curr) {
        if (strcmp(curr->key, str) == 0) return true;
        curr = curr->next;
    }
    return false;
}

void printQueue(Queue& q) {
    QueueNode* curr = q.front;
    while (curr) {
        cout << curr->key << " -> ";
        curr = curr->next;
    }
    cout << "NULL\n";
}

// Удаление дубликатов перекладыванием в новую очередь
void removeDuplicates(Queue& q) {
    Queue uniqueQ;
    while (q.front) {
        char* val = dequeue(q);
        if (!contains(uniqueQ, val)) {
            enqueue(uniqueQ, val);
        }
        delete[] val;
    }
    q = uniqueQ;
}

// Вставка после заданного ключа
void insertAfter(Queue& q, const char* targetKey, const char* newKey) {
    Queue tempQ;
    bool inserted = false;

    while (q.front) {
        char* val = dequeue(q);
        enqueue(tempQ, val);
        if (!inserted && strcmp(val, targetKey) == 0) {
            enqueue(tempQ, newKey);
            inserted = true;
        }
        delete[] val;
    }
    q = tempQ;

    if (!inserted) {
        cout << "Элемент \"" << targetKey << "\" не найден.\n";
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    Queue q;
    int n;
    char buf[256], target[256];

    cout << "Введите количество элементов: ";
    cin >> n;
    for (int i = 0; i < n; ++i) {
        cout << "Элемент " << i + 1 << ": ";
        cin >> buf;
        enqueue(q, buf);
    }

    cout << "\nИсходная очередь:\n";
    printQueue(q);

    removeDuplicates(q);
    cout << "\nПосле удаления дубликатов:\n";
    printQueue(q);

    cout << "\nПосле какого ключа вставить новый элемент? ";
    cin >> target;
    cout << "Введите новый ключ: ";
    cin >> buf;
    insertAfter(q, target, buf);

    cout << "\nИтоговая очередь:\n";
    printQueue(q);

    return 0;
}