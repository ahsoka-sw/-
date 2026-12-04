#include "PriorityQueue.h"

PriorityQueue::PriorityQueue() {
    capacity = 8;
    sz = 0;
    data = new int[capacity];
}

PriorityQueue::~PriorityQueue() {
    delete[] data;
}

void PriorityQueue::resize() {
    int newCap = capacity * 2;
    int* newData = new int[newCap];
    for (int i = 0; i < sz; i++) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    capacity = newCap;
}

void PriorityQueue::siftUp(int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (data[idx] > data[parent]) {
            int temp = data[idx];
            data[idx] = data[parent];
            data[parent] = temp;
            idx = parent;
        } else {
            break;
        }
    }
}

void PriorityQueue::siftDown(int idx) {
    while (2 * idx + 1 < sz) {
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;
        int largest = left;
        if (right < sz && data[right] > data[left])
            largest = right;
        if (data[largest] > data[idx]) {
            int temp = data[idx];
            data[idx] = data[largest];
            data[largest] = temp;
            idx = largest;
        } else {
            break;
        }
    }
}

bool PriorityQueue::empty() {
    return sz == 0;
}

int PriorityQueue::size() {
    return sz;
}

int PriorityQueue::top() {
    if (sz == 0)
        throw "PriorityQueue is empty";
    return data[0];
}

void PriorityQueue::push(int val) {
    if (sz == capacity)
        resize();
    data[sz] = val;
    siftUp(sz);
    sz++;
}

void PriorityQueue::pop() {
    if (sz == 0)
        throw "PriorityQueue is empty";
    data[0] = data[sz - 1];
    sz--;
    if (sz > 0)
        siftDown(0);
}

int PriorityQueue::extractMax() {
    if (sz == 0)
        throw "PriorityQueue is empty";
    int maxVal = data[0];
    pop();
    return maxVal;
}

void PriorityQueue::merge(const PriorityQueue& other) {
    for (int i = 0; i < other.sz; i++) {
        push(other.data[i]);
    }
}
