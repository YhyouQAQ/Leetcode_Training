#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    while(t--) {
        int n, k;
        cin >> n >> k;
        int answer;
        if (n % k == 0) {answer = n / k;}
        else if (n % k != 0) {answer = n / k + 1;}
        cout << answer << '\n';
    }
}