#pragma once

// Узел списка для хранения пары (ключ, значение)
struct SimpleNode {
    char* key;
    int val;
    SimpleNode* next;
    SimpleNode(const char* k, int v);
    ~SimpleNode();
};

// Примитивная реализация мап на основе односвязного списка
class SimpleUnorderedMap {
private:
    SimpleNode* head;
    int sz;
    // Сравнение двух строк на равенство
    bool isEqual(const char* a, const char* b);
public:
    // Конструктор 
    SimpleUnorderedMap();
    // Деструктор мап 
    ~SimpleUnorderedMap();
    // Добавление пары (ключ, значение)
    void insert(const char* k, int v);
    // Получение значения по ключу
    int get(const char* k);
    // Удаление значения по ключу
    void erase(const char* k);
    // Изменение элемента по ключу
    void update(const char* k, int newVal);
    // Проверка, имеется ли данный ключ в мап
    bool contains(const char* k);
    // Очистка всей мап
    void clear();
    // Получение размера мап
    int size();
};

