#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    cin >> s;
    int n = s.size();

    int left = 0;
    int mx = 0;
    unordered_map<char,int> last;
    for(int right = 0; right < n; right++) {
        char ch = s[right];
        auto it = last.find(ch);
        if(it != last.end() && it->second >= left) {left = it->second + 1;}
        mx = max(mx, right - left + 1);
    }
    cout << mx << '\n';
}