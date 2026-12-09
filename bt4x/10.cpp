#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    for(int i = 0; i < t; i++) {
        int n;
        cin >> n;
        vector<int> ans(n);
        int half = (n + 2) / 2;
        int cur = half;
        for(int i = 0; i < n; i++) {
            ans[i] = i % 2 == 0 ? cur + i : cur - i;
            cur = ans[i];
            // 6 : 3 2 4 1 5 0 plus 1
            // 7 : 4 3 5 2 6 1 7
            // 1 : 1
        }
        int ever = 0;
        for(int v : ans) {
            if (ever == 0) {ever = 1;} else {cout << ' ';}
            cout << v;
        }
        cout << '\n';
    }
}