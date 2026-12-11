#pragma once

// Узел списка для хранения пары (ключ, значение)
struct ListNode {
    char* key;
    int val;
    ListNode* next;
    ListNode(const char* k, int v);
    ~ListNode();
};

// Узел бинарного дерева поиска (BST) для бакета при > 8 элементов
struct BSTNode {
    char* key;
    int val;
    BSTNode* left;
    BSTNode* right;
    BSTNode(const char* k, int v);
    ~BSTNode();
};

// Бакет мап
struct Bucket {
    ListNode* head;
    BSTNode* root;
    bool isTree;
    int count;
    Bucket();
};

// Продвинутая реализация мап
class UnorderedMap {
private:
    Bucket* buckets;
    int bucketCount;
    int sz;
    // Вспомогательные функции для работы со строками char* (копирование, равенство, неравенство)
    char* copyStr(const char* s);
    bool isEqual(const char* a, const char* b);
    bool isLess(const char* a, const char* b);
    // Хэш-функция для вычисления номера бакета
    unsigned long getHash(const char* key);
    // Вспомогательные методы для работы с BST в бакете (вставка узла, поиск узла, удаление узла, очистка памяти дерева, очистка памяти списка)
    BSTNode* bstInsert(BSTNode* node, const char* k, int v, bool& added);
    BSTNode* bstFind(BSTNode* node, const char* k);
    BSTNode* bstRemove(BSTNode* node, const char* k, bool& removed);
    void clearBST(BSTNode* node);
    void clearList(ListNode* head);
    // Перестроение списка в BST (> 8 элементов) и обратно (< 6 элементов) (перевод списка в дерево, рекурсивный перенос узлов дерева в список, перевод дерева в список)
    void listToBST(Bucket& b);
    void bstToListHelper(BSTNode* node, ListNode*& head);
    void bstToList(Bucket& b);
    // Вспомогательные методы для рехеширования при loadFactor > 1.0 (вставка без проверки переполнения, перенос узлов дерева при рехешировании, удвоение бакетов и перераспределение элементов, рекурсивный вывод узлов дерева)
    void insertRaw(const char* k, int v);
    void rehashBST(BSTNode* node);
    void rehash();
    void printBST(BSTNode* node);
public:
    // Конструктор (изначально 8 бакетов)
    UnorderedMap();
    // Деструктор
    ~UnorderedMap();
    // Добавление пары (ключ, значение)
    void insert(const char* k, int v);
    // Проверка, имеется ли ключ в мапе
    bool contains(const char* k);
    // Получение значения по ключу
    int get(const char* k);
    // Изменение элемента по ключу
    void update(const char* k, int newVal);
    // Удаление значения по ключу
    void erase(const char* k);
    // Очистка всей мап
    void clear();
    // Получение размера мап
    int size();
    // Вывод всех пар ключ-значение (для Задачи 3)
    void printAll();
};
