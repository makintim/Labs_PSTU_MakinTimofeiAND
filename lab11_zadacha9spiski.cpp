#include <iostream>
#include <cstring>

using namespace std;

struct Node {
    char* key;
    Node* prev;
    Node* next;
};

// Создание нового узла
Node* createNode(const char* str) {
    Node* newNode = new Node;
    newNode->key = new char[strlen(str) + 1];
    strcpy(newNode->key, str);
    newNode->prev = nullptr;
    newNode->next = nullptr;
    return newNode;
}

// Добавление в конец списка
void append(Node*& head, Node*& tail, const char* str) {
    Node* newNode = createNode(str);
    if (!head) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}

// Вывод списка
void printList(Node* head) {
    Node* curr = head;
    while (curr) {
        cout << curr->key << " <-> ";
        curr = curr->next;
    }
    cout << "NULL\n";
}

// Удаление элементов с одинаковыми ключами (оставляем первое вхождение)
void removeDuplicates(Node*& head, Node*& tail) {
    for (Node* curr = head; curr != nullptr; curr = curr->next) {
        Node* runner = curr->next;
        while (runner != nullptr) {
            if (strcmp(curr->key, runner->key) == 0) {
                Node* toDelete = runner;
                runner = runner->next;

                if (toDelete->prev) toDelete->prev->next = toDelete->next;
                if (toDelete->next) toDelete->next->prev = toDelete->prev;
                if (toDelete == tail) tail = toDelete->prev;

                delete[] toDelete->key;
                delete toDelete;
            } else {
                runner = runner->next;
            }
        }
    }
}

// Добавление элемента после элемента с заданным ключом
void insertAfter(Node*& head, Node*& tail, const char* targetKey, const char* newKey) {
    Node* curr = head;
    while (curr) {
        if (strcmp(curr->key, targetKey) == 0) {
            Node* newNode = createNode(newKey);
            newNode->next = curr->next;
            newNode->prev = curr;
            if (curr->next) {
                curr->next->prev = newNode;
            } else {
                tail = newNode;
            }
            curr->next = newNode;
            return;
        }
        curr = curr->next;
    }
    cout << "Элемент с ключом \"" << targetKey << "\" не найден.\n";
}

int main() {
    setlocale(LC_ALL, "Russian");
    Node *head = nullptr, *tail = nullptr;
    int n;
    char buf[256], target[256];

    cout << "Введите количество элементов: ";
    cin >> n;
    for (int i = 0; i < n; ++i) {
        cout << "Элемент " << i + 1 << ": ";
        cin >> buf;
        append(head, tail, buf);
    }

    cout << "\nИсходный список:\n";
    printList(head);

    removeDuplicates(head, tail);
    cout << "\nПосле удаления дубликатов:\n";
    printList(head);

    cout << "\nПосле какого ключа вставить новый элемент? ";
    cin >> target;
    cout << "Введите новый ключ: ";
    cin >> buf;
    insertAfter(head, tail, target, buf);

    cout << "\nИтоговый список:\n";
    printList(head);

    return 0;
}