#include <bits/stdc++.h>  
using namespace std;  
  
void computeLPSArray(string pattern, int M, vector<int> &lps) {  
    int len = 0;    
    lps[0] = 0;    
    int i = 1;  
  
    while (i < M) {  
        if (pattern[i] == pattern[len]) {  
            len++;  
            lps[i] = len;  
            i++;  
        } else {  
            if (len != 0)  
                len = lps[len - 1];    
            else {  
                lps[i] = 0;  
                i++;  
            }  
        }  
    }  
}  
  
void KMPSearch(string pattern, string text) {  
    int M = pattern.size();  
    int N = text.size();  
  
    vector<int> lps(M);  
    computeLPSArray(pattern, M, lps);  
  
    int i = 0;    
    int j = 0;    
    cout << "Pattern found at positions: ";  
  
    while (i < N) {  
        if (pattern[j] == text[i]) {  
            j++;  
            i++;  
        }  
  
        if (j == M) {  
            cout << i - j << " ";  
            j = lps[j - 1];    
        }  
  
        else if (i < N && pattern[j] != text[i]) {  
            if (j != 0)  
                j = lps[j - 1];  
            else  
                i++;  
        }  
    }  
    cout << endl;  
}  
  
int main() {  
    string text, pattern;  
    cout << "Enter text: ";  
    getline(cin, text);  
    cout << "Enter pattern: ";  
    getline(cin, pattern);  
  
    KMPSearch(pattern, text);  
    return 0; 
}