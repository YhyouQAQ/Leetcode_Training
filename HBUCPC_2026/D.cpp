#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ll n, m, l;
    cin >> n >> m >> l;
    vector<ll> p(n+2);
    vector<ll> w(n+1);
    p[0] = 0;p[n+1] = l;
    for(ll i = 1; i < n + 1; i++) {
        cin >> p[i];
    }
    for(ll i = 0; i < n + 1; i++) {
        cin >> w[i];
    }
    vector<ll> t(n + 1);
    ll sum = 0;
    ll mx = 0;
    for(ll i = 0; i < n + 1; i++) {
        t[i] = (p[i+1] - p[i]) * w[i];
        sum += t[i];
        mx = max(mx, t[i]);
    }
    auto check = [&](ll T) -> bool {
        ll cur = 0;
        ll parts = 1;
        for (ll i = 0; i < n + 1; i++) {
            if (t[i] > T) return false;
            if (cur + t[i] > T) {
                parts += 1;
                cur = t[i];
            }else{
                cur += t[i];
            }
        }
        return parts - 1 <= m;
    };
    ll lo = mx;
    ll hi = sum;
    while(lo < hi) {
        ll mid = (hi - lo) / 2 + lo;
        if (check(mid)){
            hi = mid;
        }else{
            lo = mid + 1;
        }
    }
    cout << lo << '\n';
}