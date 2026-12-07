#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    for(int i = 0; i < t; i++) {
        int n , m;
        cin >> n >> m;
        vector<int> occupied;
        for(int i = 0; i < m; i++) {
            int oc;
            cin >> oc;
            occupied.push_back(oc);
        }
        sort(occupied.begin(),occupied.end());
        occupied.erase(unique(occupied.begin(),occupied.end()), occupied.end());

        m = occupied.size();
        if(m == 0) {cout << 1 << ' ' << n << '\n'; break;}
        if(m == 1) {cout << occupied[0] + 1 << ' ' << n - 1 << '\n'; break;}
        if(m == n) {cout << 0 << ' ' << n << '\n'; break;}

        int mx_len = 0;
        int start = -1;// -1 means 无

        for(int i = 1; i < m; i++) {
            int len = occupied[i + 1] - occupied[i] - 1;
            if(len > mx_len) {mx_len = len; start = }
        }
            


    }
}