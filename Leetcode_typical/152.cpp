//这是题设错误时正确的代码
//非连续子数组的乘积最大值
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    cin >> n;
    vector<ll> nums(n);
    int ans_f = 0;
    int ans_0 = 0;
    int ans_z = 0;
    for(int i = 0; i < n; i++) {
        cin >> nums[i];
        if(nums[i] < 0) {ans_f++;}
        if(nums[i] == 0) {ans_0++;}
        if(nums[i] > 0) {ans_z++;}
    }
    sort(nums.begin(),nums.end());
    //+ > 0 > -
    // + = (-) ^ 2
    // + = (+) ^ n
    // 0 = 0 * all
    // - = (-) ^ 1
    if(ans_f == 1 && n == 1) {
        cout << nums[0] << '\n';
        return 0;
    }else if (ans_f + ans_0 == n && ans_f == 1) {
        cout << 0 << '\n';
        return 0;
    }else {
        queue<int> q_f;
        queue<int> q_z;
        for(int i = 0; i < n; i++) {
            if(nums[i] <= -1) {q_f.push(nums[i]);}
            if(nums[i] >= 1) {q_z.push(nums[i]);}
        }
        while((int)q_f.size() >= 2) {
            int a1 = q_f.front();q_f.pop();
            int a2 = q_f.front();q_f.pop();
            q_z.push(a1 * a2);
        }
        if ((int)q_z.size() != 0) {
            ll ans = 1;
            while ((int)q_z.size() > 0) {
                ans *= q_z.front();q_z.pop();
            }
            cout << ans << '\n';
            return 0;
        }else if((int)q_z.size() == 0) {
            int p = 0;
            while(nums[p] < 0) {
                p++;
            }
            int xy1f = 0;
            int xy1z = 0;
            if(ans_f >= 2) {
                xy1f = nums[p-1] * nums[p-2];
            }
            if(ans_z >= 1) {
                xy1z = nums[n-1];
            }
            cout << max(xy1f,xy1z) << '\n';
            return 0;
        }
    }
}