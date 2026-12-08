#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, m, q;
        cin >> n >> m >> q;
        vector<vector<int>> bell(n,vector<int> (m));
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {
                cin >> bell[i][j];
            }
            sort(bell[i].begin(),bell[i].end());
        }

        
        while(q--) {
            char error = 0;
            int x;
            long long ans = 0;
            cin >> x;
            for(int i = 0; i < n; i++) {
                auto it = lower_bound(bell[i].begin(),bell[i].end(),x);
                if(it == bell[i].end()) {error = 1; break;}
                ans += *it;
                x = *it;
            }
            if(error == 1) {cout << -1 << '\n';continue;}
            cout << ans << '\n';
        }
    }
}