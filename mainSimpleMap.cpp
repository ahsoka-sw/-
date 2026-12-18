#include <iostream>
#include "SimpleUnorderedMap.h"

using namespace std;

int main() {
    SimpleUnorderedMap mp;
    int m;
    cin >> m;
    for (int i = 0; i < m; i++) {
        char s;
        cin >> s;
        try {
            if (s == 'a') {
                char k[256];
                int v;
                cin >> k >> v;
                mp.insert(k, v);
            } 
            else if (s == 'g') {
                char k[256];
                cin >> k;
                cout << mp.get(k) << endl;
            } 
            else if (s == 'u') {
                char k[256];
                int v;
                cin >> k >> v;
                mp.update(k, v);
            } 
            else if (s == 'd') {
                char k[256];
                cin >> k;
                mp.erase(k);
            } 
            else if (s == 'f') {
                char k[256];
                cin >> k;
                cout << mp.contains(k) << endl;
            } 
            else if (s == 'c') 
                mp.clear();
            else if (s == 's') 
                cout << mp.size() << endl;
        } 
        catch (const char* msg) {
            cout << "Error: " << msg << endl;
        }
    }
}
