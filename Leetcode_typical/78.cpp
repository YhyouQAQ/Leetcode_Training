#include <bits/stdc++.h>
using namespace std;
vector<vector<int>> solve(vector<int> nums) {
    //返回所有子集
    int n = nums.size();
    vector<vector<int>> ans;
    ans.push_back({});
    auto step = [&ans](int p) {
        int count = ans.size();
        vector<vector<int>> carry;
        for(int i = 0; i < count; i++) {
            vector<int> ed = ans.back();
            ans.pop_back();
            carry.push_back(ed);
            ed.push_back(p);
            carry.push_back(ed);
        }
        ans = carry;
    };
    for(int p : nums) {
        step(p);
    }
    return ans;
}