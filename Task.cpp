#include <iostream>
#include "UnorderedMap.h"

using namespace std;

int main() {
    char line[4096];
    cin.getline(line, 4096);
    UnorderedMap freq;
    char word[256];
    int wIdx = 0;
    for (int i = 0; ; i++) {
        if (line[i] != ' ' && line[i] != '\0') 
            word[wIdx++] = line[i];
        else {
            if (wIdx > 0) {
                word[wIdx] = '\0';
                if (freq.contains(word)) {
                    int cur = freq.get(word);
                    freq.update(word, cur + 1);
                } 
                else 
                    freq.insert(word, 1);
                wIdx = 0;
            }
            if (line[i] == '\0') 
                break;
        }
    }
    freq.printAll();
}