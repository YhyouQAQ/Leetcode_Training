#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
bool check(ll t) {
    __int128 lo = 1, hi = t;
    while(lo <= hi) {
        __int128 i = lo + (hi - lo) / 2;
        __int128 eq = i * i;
        if (eq == t) return true;
        else if (eq > t) hi = i - 1;
        else lo = i + 1;
    }
return false;
}
//易错点是在这里的<=因为其他二分在相等时有收尾所以不需要再循环一次
//但此处只有循环内能返回真值
int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for(int i = 0; i < n; i++) {cin >> a[i];}
    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if(check(a[i] * a[j])) {cout << i+1 << ' ' << j+1 << '\n'; return 0;}
        }
    }
    //问题也在这里的for剪枝循环必须不能用自己乘自己
    //但j如果要为i+1就容易出界必须处理
    cout << -1 << '\n';
    return 0;
}