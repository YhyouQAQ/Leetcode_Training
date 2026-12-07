#include <bits/stdc++.h>
#include <algorithm>
using namespace std;
int main() {
    long long t;
    cin >> t;
    for(long long i = 0; i < t; i++) {
        long long n;
        cin >> n;
        vector<vector<long long>> aip;
        for(long long i = 0; i < n; i++) {
            long long a, p;
            cin >> a >> p;
            aip.push_back({a,i,p});
        }
        sort(aip.begin(),aip.end());
        long long time = 0;
        long long ans = 0;
        for(long long i = 0; i < n; i++) {
            long long a = aip[i][0];
            long long p = aip[i][2];
            if(time < a) time = a;
            ans += time - a;
            time += p;
        }
        cout << ans << '\n';
    }
}