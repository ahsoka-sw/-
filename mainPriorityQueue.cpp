#include <iostream>
#include "PriorityQueue.h"
using namespace std;

int main() {
    PriorityQueue pq1;
    PriorityQueue pq2;
    int m;
    cin >> m;
    for (int i = 0; i < m; i++) {
        char s;
        cin >> s;
        try {
            if (s == 'a') {
                int val;
                cin >> val;
                pq1.push(val);
            } 
            else if (s == 'b') {
                int val;
                cin >> val;
                pq2.push(val);
            } 
            else if (s == 't') 
                cout << pq1.top() << endl;
            else if (s == 'p') 
                pq1.pop();
            else if (s == 'e') 
                cout << pq1.extractMax() << endl;
            else if (s == 'm') 
                pq1.merge(pq2);
        } 
        catch (const char* msg) {
            cout << "Error: " << msg << endl;
        }
    }
}
