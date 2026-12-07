#include <bits/stdc++.h>
#include <algorithm>
using namespace std;
int main() {
    int t;
    cin >> t;
    for(int i = 0; i < t; i++) {
        int n;
        cin >> n;
        vector<vector<int>> aip;
        for(int i = 0; i < n; i++) {
            int a, p;
            cin >> a >> p;
            aip.push_back({a,i,p});
        }
        sort(aip.begin(),aip.end());
        int ACP = -1;//完成指针
        int time = 0;
        int nump = 0;
        int ans_wait_time = 0;
        while(ACP < n-1) {
            int a = aip[ACP + 1][0];
            int p = aip[ACP + 1][2];
            if (time < a) {time = a;continue;}
            else {
                int time_orgin = time;
                time = a;
                while (nump < n && aip[nump][0] <= time ) {nump++;}
                for (int i = ACP; i < nump; i++) {
                    int a_in = aip[i+1][0];
                    ans_wait_time += time - a_in;
                }
                ACP++;
            }
        }
        cout << ans_wait_time << '\n';
    }
}