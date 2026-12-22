#include <iostream>
#include <cstring>

using namespace std;

struct StackNode {
    char* key;
    StackNode* next;
};

void push(StackNode*& top, const char* str) {
    StackNode* newNode = new StackNode;
    newNode->key = new char[strlen(str) + 1];
    strcpy(newNode->key, str);
    newNode->next = top;
    top = newNode;
}

char* pop(StackNode*& top) {
    if (!top) return nullptr;
    StackNode* temp = top;
    char* str = temp->key;
    top = top->next;
    delete temp;
    return str;
}

bool contains(StackNode* top, const char* str) {
    while (top) {
        if (strcmp(top->key, str) == 0) return true;
        top = top->next;
    }
    return false;
}

void printStack(StackNode* top) {
    while (top) {
        cout << top->key << " -> ";
        top = top->next;
    }
    cout << "NULL\n";
}

// Удаление дубликатов с помощью временного стека
void removeDuplicates(StackNode*& top) {
    StackNode* tempStack = nullptr;
    while (top) {
        char* val = pop(top);
        if (!contains(tempStack, val)) {
            push(tempStack, val);
        }
        delete[] val;
    }
    // Возвращаем обратно, чтобы сохранить исходный порядок
    while (tempStack) {
        char* val = pop(tempStack);
        push(top, val);
        delete[] val;
    }
}

// Вставка после элемента с заданным ключом (с учетом направления от вершины)
void insertAfter(StackNode*& top, const char* targetKey, const char* newKey) {
    StackNode* tempStack = nullptr;
    bool inserted = false;

    while (top) {
        char* val = pop(top);
        push(tempStack, val);
        if (!inserted && strcmp(val, targetKey) == 0) {
            push(tempStack, newKey);
            inserted = true;
        }
        delete[] val;
    }

    while (tempStack) {
        char* val = pop(tempStack);
        push(top, val);
        delete[] val;
    }

    if (!inserted) {
        cout << "Элемент \"" << targetKey << "\" не найден.\n";
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    StackNode* top = nullptr;
    int n;
    char buf[256], target[256];

    cout << "Введите количество элементов: ";
    cin >> n;
    for (int i = 0; i < n; ++i) {
        cout << "Элемент " << i + 1 << ": ";
        cin >> buf;
        push(top, buf);
    }

    cout << "\nИсходный стек (от вершины):\n";
    printStack(top);

    removeDuplicates(top);
    cout << "\nПосле удаления дубликатов:\n";
    printStack(top);

    cout << "\nПосле какого ключа вставить новый элемент? ";
    cin >> target;
    cout << "Введите новый ключ: ";
    cin >> buf;
    insertAfter(top, target, buf);

    cout << "\nИтоговый стек:\n";
    printStack(top);

    return 0;
}