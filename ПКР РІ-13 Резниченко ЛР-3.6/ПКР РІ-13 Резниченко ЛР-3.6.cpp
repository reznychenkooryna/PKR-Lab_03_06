#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

// Структура вузла черги
struct Node {
    std::string word;
    Node* next;
};

// Структура для керування чергою
struct Queue {
    Node* head = nullptr;
    Node* tail = nullptr;
};

// --- Підпрограми роботи з чергою ---

// Додавання елемента в чергу (Enqueue)
void enqueue(Queue& q, const std::string& value) {
    Node* newNode = new Node{ value, nullptr };
    if (q.tail == nullptr) {
        q.head = q.tail = newNode;
    }
    else {
        q.tail->next = newNode;
        q.tail = newNode;
    }
}

// Видалення одного елемента (Dequeue)
bool dequeue(Queue& q) {
    if (q.head == nullptr) return false;
    Node* temp = q.head;
    q.head = q.head->next;
    if (q.head == nullptr) q.tail = nullptr;
    delete temp;
    return true;
}

// Очищення всієї черги
void destroyQueue(Queue& q) {
    while (dequeue(q));
}

// --- Функції за варіантом завдання ---

// 1. Сформувати чергу з файлу
void fillQueueFromFile(Queue& q, const std::string& filename) {
    std::ifstream file(filename);
    std::string word;
    if (file.is_open()) {
        while (file >> word) {
            enqueue(q, word);
        }
        file.close();
    }
}

// 2. Роздрукувати чергу
void printQueue(const Queue& q) {
    Node* curr = q.head;
    if (!curr) {
        std::cout << "Queue is empty." << std::endl;
        return;
    }
    std::cout << "Queue elements: " << std::endl;
    while (curr) {
        std::cout << "[" << curr->word << "] -> ";
        curr = curr->next;
    }
    std::cout << "NULL" << std::endl;
}

// 3. Визначити кількість елементів (повертає значення)
int countElements(const Queue& q) {
    int count = 0;
    Node* curr = q.head;
    while (curr) {
        count++;
        curr = curr->next;
    }
    return count;
}

// 4. Пошук слів заданої довжини (повертає нову чергу за завданням)
Queue findWordsByLength(const Queue& q, int length) {
    Queue result;
    Node* curr = q.head;
    while (curr) {
        if (curr->word.length() == length) {
            enqueue(result, curr->word);
        }
        curr = curr->next;
    }
    return result;
}

int main() {
    Queue mainQueue;
    std::string filename = "words.txt";

    // Створення тестового файлу
    std::ofstream out(filename);
    out << "sky sun flower coding algorithm logic cplusplus";
    out.close();

    // 1. Формування
    fillQueueFromFile(mainQueue, filename);

    // 2. Виведення
    printQueue(mainQueue);

    // 3. Кількість елементів
    int total = countElements(mainQueue);
    std::cout << "\nTotal elements: " << total << std::endl;

    // 4. Фільтрація за довжиною
    int targetLen;
    std::cout << "\nEnter word length to search: ";
    std::cin >> targetLen;

    Queue filteredQueue = findWordsByLength(mainQueue, targetLen);
    std::cout << "Words with length " << targetLen << ":" << std::endl;
    printQueue(filteredQueue);

    // 5. Знищення на вимогу
    char choice;
    std::cout << "\nDestroy main queue? (y/n): ";
    std::cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        destroyQueue(mainQueue);
        std::cout << "Main queue destroyed." << std::endl;
    }

    // Очищення пам'яті залишків
    destroyQueue(mainQueue);
    destroyQueue(filteredQueue);

    return 0;
}