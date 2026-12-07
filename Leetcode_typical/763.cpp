#include <bits/stdc++.h>
using namespace std;
vector<int> solve(string s) {
    vector<int> last(26,0);
    for(int i = 0; i < (int)s.size(); i++) {
        last[s[i] - 'a'] = i;
    }
    vector<int> res;
    int start = 0;
    int end = 0;
    for(int i = 0; i < (int)s.size(); i++) {
        end = max(end, last[s[i] - 'a']);
        if (i == end) {
            res.push_back(end - start + 1);
            start = i + 1;
        }
    }
    return res;
}