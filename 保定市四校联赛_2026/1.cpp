#include <bits/stdc++.h>
using namespace std;
//取大整除
int main() {
    int t;
    cin >> t;
    for(int i = 0; i < t; i++) {
        int n, k;
        cin >> n >> k;
        if(n % k == 0) {cout << n / k << '\n';}
        else {cout << n / k + 1 << '\n';}
    }
}