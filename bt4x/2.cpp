#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ll t;
    cin >> t;
    while (t--) {
        ll n;
        cin >> n;
        vector<vector<ll>> aip;
        for(ll i = 0; i < n; i++) {
            ll a, p;
            cin >> a >> p;
            aip.push_back({a, i, p});
        }
        sort(aip.begin(), aip.end());
        ll time = 0;
        ll ans = 0;
        for(ll i = 0; i < n; i++) {
            ll a = aip[i][0];
            ll p = aip[i][2];
            if(time < a) {time = a;}
            ans += (time - a);
            time += p;
        }
        cout << ans << '\n';
    }
}