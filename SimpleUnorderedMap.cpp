#include "SimpleUnorderedMap.h"

SimpleNode::SimpleNode(const char* k, int v) {
    int len = 0;
    while (k[len] != '\0') {
        len++;
    }
    key = new char[len + 1];
    for (int i = 0; i <= len; i++) {
        key[i] = k[i];
    }
    val = v;
    next = nullptr;
}

SimpleNode::~SimpleNode() {
    delete[] key;
}

bool SimpleUnorderedMap::isEqual(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

SimpleUnorderedMap::SimpleUnorderedMap() {
    head = nullptr;
    sz = 0;
}

SimpleUnorderedMap::~SimpleUnorderedMap() {
    clear();
}

void SimpleUnorderedMap::insert(const char* k, int v) {
    for (SimpleNode* cur = head; cur != nullptr; cur = cur->next) {
        if (isEqual(cur->key, k)) {
            cur->val = v;
            return;
        }
    }
    SimpleNode* newNode = new SimpleNode(k, v);
    newNode->next = head;
    head = newNode;
    sz++;
}

int SimpleUnorderedMap::get(const char* k) {
    for (SimpleNode* cur = head; cur != nullptr; cur = cur->next) {
        if (isEqual(cur->key, k)) 
            return cur->val;
    }
    throw "Key not found";
}

void SimpleUnorderedMap::erase(const char* k) {
    SimpleNode* cur = head;
    SimpleNode* prev = nullptr;
    while (cur != nullptr) {
        if (isEqual(cur->key, k)) {
            if (prev == nullptr) 
                head = cur->next;
            else 
                prev->next = cur->next;
            delete cur;
            sz--;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
    throw "Key not found";
}

void SimpleUnorderedMap::update(const char* k, int newVal) {
    for (SimpleNode* cur = head; cur != nullptr; cur = cur->next) {
        if (isEqual(cur->key, k)) {
            cur->val = newVal;
            return;
        }
    }
    throw "Key not found";
}

bool SimpleUnorderedMap::contains(const char* k) {
    for (SimpleNode* cur = head; cur != nullptr; cur = cur->next) {
        if (isEqual(cur->key, k)) 
            return true;
    }
    return false;
}

void SimpleUnorderedMap::clear() {
    while (head != nullptr) {
        SimpleNode* temp = head;
        head = head->next;
        delete temp;
    }
    sz = 0;
}

int SimpleUnorderedMap::size() {
    return sz;
}


