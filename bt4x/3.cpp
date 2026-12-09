#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    while(t--) {
        int n, q;
        cin >> n >> q;
        vector<int> history;
        unordered_map<int,int> nums;
        for(int i = 1; i <= n; i++) {
            nums[i] = 0;
        }
        int answer = 0;
        while(q--) {
            int op;
            cin >> op;
            switch(op) {
                case 1:{
                    int x;
                    cin >> x;
                    nums[x]++;
                    if(nums[x] == 1) {answer++;}
                    history.push_back(x);
                    break;}
                case 2:{
                    if((int)history.size() <= 0) continue;
                    int y = history.back();
                    history.pop_back();
                    nums[y]--;
                    if(nums[y] == 0) {answer--;}
                    break;}
                case 3:
                    cout << answer << '\n';
                    break;
            }
        }
    }
}