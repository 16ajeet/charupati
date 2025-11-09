#include <bits/stdc++.h>  
using namespace std;  
  
#define NO_OF_CHARS 256  
  
int getNextState(string pattern, int M, int state, int x) {  
    if (state < M && x == pattern[state])  
        return state + 1;  
  
    for (int ns = state; ns > 0; ns--) {  
        if (pattern[ns - 1] == x) {  
            int i = 0;  
            for (i = 0; i < ns - 1; i++)  
                if (pattern[i] != pattern[state - ns + 1 + i])  
                    break;  
            if (i == ns - 1)  
                return ns;  
        }  
    }  
  
    return 0;  
}  
  
void computeTF(string pattern, int M, int TF[][NO_OF_CHARS]) {  
    for (int state = 0; state <= M; ++state)  
        for (int x = 0; x < NO_OF_CHARS; ++x)  
            TF[state][x] = getNextState(pattern, M, state, x);  
}  
  
void search(string pattern, string text) {  
    int M = pattern.size();  
    int N = text.size();  
  
    int TF[M + 1][NO_OF_CHARS];  
    computeTF(pattern, M, TF);  
  
    int state = 0;  
    cout << "Pattern found at positions: ";  
    for (int i = 0; i < N; i++) {  
        state = TF[state][text[i]];  
        if (state == M)  
            cout << i - M + 1 << " ";  
    }  
    cout << endl;  
}  
  
int main() {  
    string text, pattern;  
    cout << "Enter text: ";  
    getline(cin, text);  
    cout << "Enter pattern: ";  
    getline(cin, pattern);  
  
    search(pattern, text);  
    return 0;  
}