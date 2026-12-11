#include "UnorderedMap.h"
#include <iostream>

using namespace std;

ListNode::ListNode(const char* k, int v) {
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

ListNode::~ListNode() {
    delete[] key;
}

BSTNode::BSTNode(const char* k, int v) {
    int len = 0;
    while (k[len] != '\0') {
        len++;
    }
    key = new char[len + 1];
    for (int i = 0; i <= len; i++) {
        key[i] = k[i];
    }
    val = v;
    left = nullptr;
    right = nullptr;
}

BSTNode::~BSTNode() {
    delete[] key;
}

Bucket::Bucket() {
    head = nullptr;
    root = nullptr;
    isTree = false;
    count = 0;
}

char* UnorderedMap::copyStr(const char* s) {
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    char* res = new char[len + 1];
    for (int i = 0; i <= len; i++) {
        res[i] = s[i];
    }
    return res;
}

bool UnorderedMap::isEqual(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) 
            return false;
        i++;
    }
    return a[i] == b[i];
}

bool UnorderedMap::isLess(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] < b[i]) 
            return true;
        if (a[i] > b[i]) 
            return false;
        i++;
    }
    return a[i] == '\0' && b[i] != '\0';
}

UnorderedMap::UnorderedMap() {
    bucketCount = 8;
    sz = 0;
    buckets = new Bucket[bucketCount];
}

UnorderedMap::~UnorderedMap() {
    clear();
    delete[] buckets;
}

unsigned long UnorderedMap::getHash(const char* key) {
    unsigned long hash = 5381;
    for (int i = 0; key[i] != '\0'; i++) {
        hash = ((hash << 5) + hash) + key[i];
    }
    return hash % bucketCount;
}

BSTNode* UnorderedMap::bstInsert(BSTNode* node, const char* k, int v, bool& added) {
    if (!node) {
        added = true;
        return new BSTNode(k, v);
    }
    if (isLess(k, node->key)) 
        node->left = bstInsert(node->left, k, v, added);
    else if (isLess(node->key, k)) 
        node->right = bstInsert(node->right, k, v, added);
    else 
        node->val = v;
    return node;
}

BSTNode* UnorderedMap::bstFind(BSTNode* node, const char* k) {
    if (!node || isEqual(node->key, k)) 
        return node;
    if (isLess(k, node->key)) 
        return bstFind(node->left, k);
    return bstFind(node->right, k);
}

BSTNode* UnorderedMap::bstRemove(BSTNode* node, const char* k, bool& removed) {
    if (!node) 
        return nullptr;
    if (isLess(k, node->key)) 
        node->left = bstRemove(node->left, k, removed);
    else if (isLess(node->key, k)) 
        node->right = bstRemove(node->right, k, removed);
    else {
        removed = true;
        if (!node->left || !node->right) {
            BSTNode* temp = node->left ? node->left : node->right;
            delete node;
            return temp;
        }
        BSTNode* minNode = node->right;
        while (minNode->left) {
            minNode = minNode->left;
        }
        delete[] node->key;
        node->key = copyStr(minNode->key);
        node->val = minNode->val;
        bool dummy = false;
        node->right = bstRemove(node->right, minNode->key, dummy);
    }
    return node;
}

void UnorderedMap::clearBST(BSTNode* node) {
    if (!node) 
        return;
    clearBST(node->left);
    clearBST(node->right);
    delete node;
}

void UnorderedMap::clearList(ListNode* head) {
    while (head) {
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
}

void UnorderedMap::listToBST(Bucket& b) {
    while (b.head) {
        bool dummy = false;
        b.root = bstInsert(b.root, b.head->key, b.head->val, dummy);
        ListNode* temp = b.head;
        b.head = b.head->next;
        delete temp;
    }
    b.isTree = true;
}

void UnorderedMap::bstToListHelper(BSTNode* node, ListNode*& head) {
    if (!node) 
        return;
    bstToListHelper(node->left, head);
    ListNode* newNode = new ListNode(node->key, node->val);
    newNode->next = head;
    head = newNode;
    bstToListHelper(node->right, head);
    delete node;
}

void UnorderedMap::bstToList(Bucket& b) {
    bstToListHelper(b.root, b.head);
    b.root = nullptr;
    b.isTree = false;
}

void UnorderedMap::rehashBST(BSTNode* node) {
    if (!node) 
        return;
    rehashBST(node->left);
    insertRaw(node->key, node->val);
    rehashBST(node->right);
    delete node;
}

void UnorderedMap::insertRaw(const char* k, int v) {
    Bucket& b = buckets[getHash(k)];
    if (!b.isTree) {
        for (ListNode* cur = b.head; cur; cur = cur->next) {
            if (isEqual(cur->key, k)) {
                cur->val = v;
                return;
            }
        }
        ListNode* newNode = new ListNode(k, v);
        newNode->next = b.head;
        b.head = newNode;
        b.count++;
        sz++;
        if (b.count > 8) 
            listToBST(b);
    } 
    else {
        bool added = false;
        b.root = bstInsert(b.root, k, v, added);
        if (added) {
            b.count++;
            sz++;
        }
    }
}

void UnorderedMap::rehash() {
    Bucket* oldBuckets = buckets;
    int oldCount = bucketCount;
    bucketCount *= 2;
    buckets = new Bucket[bucketCount];
    sz = 0;
    for (int i = 0; i < oldCount; i++) {
        if (!oldBuckets[i].isTree) {
            while (oldBuckets[i].head) {
                insertRaw(oldBuckets[i].head->key, oldBuckets[i].head->val);
                ListNode* temp = oldBuckets[i].head;
                oldBuckets[i].head = oldBuckets[i].head->next;
                delete temp;
            }
        } 
        else 
            rehashBST(oldBuckets[i].root);
    }
    delete[] oldBuckets;
}

void UnorderedMap::insert(const char* k, int v) {
    insertRaw(k, v);
    if ((double)sz / bucketCount > 1.0) 
        rehash();
}

bool UnorderedMap::contains(const char* k) {
    Bucket& b = buckets[getHash(k)];
    if (!b.isTree) {
        for (ListNode* cur = b.head; cur; cur = cur->next) {
            if (isEqual(cur->key, k)) 
                return true;
        }
        return false;
    }
    return bstFind(b.root, k) != nullptr;
}

int UnorderedMap::get(const char* k) {
    Bucket& b = buckets[getHash(k)];
    if (!b.isTree) {
        for (ListNode* cur = b.head; cur; cur = cur->next) {
            if (isEqual(cur->key, k)) 
                return cur->val;
        }
        throw "Key not found";
    }
    BSTNode* node = bstFind(b.root, k);
    if (!node) 
        throw "Key not found";
    return node->val;
}

void UnorderedMap::update(const char* k, int newVal) {
    Bucket& b = buckets[getHash(k)];
    if (!b.isTree) {
        for (ListNode* cur = b.head; cur; cur = cur->next) {
            if (isEqual(cur->key, k)) {
                cur->val = newVal;
                return;
            }
        }
        throw "Key not found";
    }
    BSTNode* node = bstFind(b.root, k);
    if (!node) 
        throw "Key not found";
    node->val = newVal;
}

void UnorderedMap::erase(const char* k) {
    Bucket& b = buckets[getHash(k)];
    if (!b.isTree) {
        ListNode* cur = b.head;
        ListNode* prev = nullptr;
        while (cur) {
            if (isEqual(cur->key, k)) {
                if (!prev) 
                    b.head = cur->next;
                else 
                    prev->next = cur->next;
                delete cur;
                b.count--;
                sz--;
                return;
            }
            prev = cur;
            cur = cur->next;
        }
        throw "Key not found";
    } 
    else {
        bool removed = false;
        b.root = bstRemove(b.root, k, removed);
        if (!removed) 
            throw "Key not found";
        b.count--;
        sz--;
        if (b.count < 6) 
            bstToList(b);
    }
}

void UnorderedMap::clear() {
    for (int i = 0; i < bucketCount; i++) {
        if (!buckets[i].isTree) 
            clearList(buckets[i].head);
        else 
            clearBST(buckets[i].root);
        buckets[i] = Bucket();
    }
    sz = 0;
}

int UnorderedMap::size() {
    return sz;
}

void UnorderedMap::printBST(BSTNode* node) {
    if (!node) 
        return;
    printBST(node->left);
    cout << node->key << ": " << node->val << endl;
    printBST(node->right);
}

void UnorderedMap::printAll() {
    for (int i = 0; i < bucketCount; i++) {
        if (!buckets[i].isTree) {
            for (ListNode* cur = buckets[i].head; cur; cur = cur->next) {
                cout << cur->key << ": " << cur->val << endl;
            }
        } 
        else 
            printBST(buckets[i].root);
    }
}
