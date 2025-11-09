#include <bits/stdc++.h>
using namespace std;
#define d 256   
#define q 101   
long long naiveOps = 0;
long long rabinKarpOps = 0;
int countOccurrencesNaive(string text, string pattern) {
    int n = text.size();
    int m = pattern.size();
    int count = 0;
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && text[i + j] == pattern[j]) {
            naiveOps++;
            j++;
        }
        if (j < m) naiveOps++;
        if (j == m) {
            cout << "Naive: Found at index " << i << "\n";
            count++;
        }
    }
    return count;
}
int countOccurrencesRabinKarp(string text, string pattern) {
    int n = text.size();
    int m = pattern.size();
    if (m > n) return 0;
    int p = 0, t = 0, h = 1, count = 0;
    for (int i = 0; i < m - 1; i++)
        h = (h * d) % q;
    for (int i = 0; i < m; i++) {
        p = (d * p + pattern[i]) % q;
        t = (d * t + text[i]) % q;
    }
    for (int i = 0; i <= n - m; i++) {
        if (p == t) {
            int j;
            for (j = 0; j < m; j++) {
                rabinKarpOps++;
                if (text[i + j] != pattern[j])
                    break;
            }
            if (j == m) {
                cout << "Rabin-Karp: Found at index " << i << "\n";
                count++;
            }
        }
        if (i < n - m) {
            t = (d * (t - text[i] * h) + text[i + m]) % q;
            if (t < 0) t += q;
        }
    }

    return count;
}
int main() {
    string text, pattern;
    cout << "Enter the text: ";
    getline(cin, text);
    cout << "Enter the pattern: ";
    getline(cin, pattern);
    int countNaive = countOccurrencesNaive(text, pattern);
    cout << "Naive: Pattern occurs " << countNaive << " times\n";
    cout << "Naive total operations: " << naiveOps << "\n\n";
    int countRK = countOccurrencesRabinKarp(text, pattern);
    cout << "Rabin-Karp: Pattern occurs " << countRK << " times\n";
    cout << "Rabin-Karp total operations: " << rabinKarpOps << "\n\n";
    return 0;
}