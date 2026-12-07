#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    for(int i = 0; i < t; i++) {
        //依旧你需要独立处理多组输入
        //i在后面的代码中可以随意遮蔽，在此处仅作计次使用
        int n, m;
        cin >> n >> m;
        vector<bool> seat(n,0);
        for(int i = 0; i < m; i++) {
            int a;
            cin >> a;
            seat[a-1] = 1;
        }
        int cur = 0;
        int mx = 0;
        int p_memory = 0;
        //
        if(m == n) {cout << 0 << ' ' << n << '\n';}

        for(int i = 0; i < n; i++) {
            int p = i % n;
            if(seat[p] == 0) {
                cur++;
            }
            if(seat[p] == 1) {
                if (cur > mx) {
                    mx = cur;
                    p_memory = p;
                }
                cur = 0;
            }
        }
        //输出起点编号时，应转化为1-based
        cout << mx << ' ' << p_memory + 1 << '\n';
    }
}