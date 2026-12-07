#include <bits/stdc++.h>
#include <algorithm>
using namespace std;
int main() {
    int t;
    cin >> t;
    for(int i = 0; i < t; i++) {
        int n, m;
        cin >> n >> m;
        vector<int> am(m);
        for(int i = 0; i < m; i++) {
            cin >> am[i];
        }
        sort(am.begin(), am.end());
        am.erase(unique(am.begin(),am.end()),am.end());
        m = am.size();
        int mx = 0;
        int pos = -1; // 0-based

        for(int i = m; i < 2 * m; i++) {
            // (i - 1) % m;
            int ch;
            if(am[i % m] > am[(i - 1) % m]){ch = am[i % m] - am[(i - 1) % m] - 1;}
            else{ch = am[i % m] - am[(i - 1) % m] - 1 + n;}
            if(ch > mx) {mx = ch; pos = (am[(i - 1) % m]) % n;}
        }
        cout << mx << ' ' << pos + 1 << '\n';

    }
}