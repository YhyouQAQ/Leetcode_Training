#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    for(int _ = 0; _ < t; _++) {
        int n, q;
        cin >> n >> q;
        vector<int> diff(n+1,0);
        for(int i = 0; i < q; i++) {
            int l, r;
            cin >> l >> r;
            l--;
            diff[l]++;
            diff[r]--;
        }
        int cur = 0;
        int mx = 0;
        int ans = 0;
        for(int i = 0; i < n; i++) {
            cur += diff[i];
            if(cur > mx) {
                ans = 1;
                mx = cur;
            }else if(cur == mx) {
                ans++;
            }
        }
        cout << mx << ' ' << ans << '\n';
    }
}