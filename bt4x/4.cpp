#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;cin >> t;
    while (t--) {
        int n, m; cin >> n >> m;
        vector<int> oc;
        for(int i = 0; i < m; i++) {
            int ocseat;cin >> ocseat;
            oc.push_back(ocseat);
        }

        sort(oc.begin(),oc.end());
        oc.erase(unique(oc.begin(),oc.end()), oc.end());

        int mx_len = 0;
        int pos = 0;
        m = (int)oc.size();
        if (m == 0) {
            mx_len = n;
            pos = 1;
        }else if (m == n) {
            mx_len = 0;
            pos = 0;
        }else if (m == 1) {
            mx_len = n - 1;
            pos = oc.front() == n ? 1 : oc.front() + 1;
        }else {
            int len = (oc.front() - 0) + (n - oc.back()) - 1;
            if(len > mx_len) {
                mx_len = len;
                pos = oc.back() == n ? 1 : oc.back() + 1;
            }
            for(int i = 1; i < m; i++) {
                len = oc[i] - oc[i-1] - 1;
                if(len > mx_len) {
                    mx_len = len;
                    pos = oc[i-1] + 1;
                }
            }
        }
        cout << mx_len << ' ' << pos << '\n';
    }
}