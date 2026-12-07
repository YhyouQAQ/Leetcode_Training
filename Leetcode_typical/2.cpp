#include <bits/stdc++.h>
using namespace std;
struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v = 0, ListNode* nxt = nullptr) : val(v) , next(nxt) {}
};
ListNode* buildList(const vector<int>& arr) {
    ListNode* dummy = new ListNode(0);
    ListNode* cur = dummy;
    for(int v : arr) {
        cur->next = new ListNode(v);
        cur = cur->next;
    }
    return dummy->next;
}
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; i++) {
        cin >> a[i];
    }
    int m;
    cin >> m;
    vector<int> b(m);
    for(int i = 0; i < m; i++) {
        cin >> b[i];
    }
    ListNode* l1 = buildList(a);
    ListNode* l2 = buildList(b);
    int carry = 0;
    vector<int> out;
    while (l1 != nullptr || l1 != nullptr || carry != 0) {
        int x = l1 == nullptr ? 0 : l1->val;
        int y = l2 == nullptr ? 0 : l2->val;
        int total = x + y + carry;
        int carry = total / 10;
        out.push_back(total % 10);
        if(l1 != nullptr) {l1 = l1->next;}
        if(l2 != nullptr) {l2 = l2->next;}
    }
    ListNode* OUT = buildList(out);
    while(OUT != nullptr) {
        cout << OUT->val;
        if (OUT->next != nullptr) {cout << ' ';}
        OUT = OUT->next;
    }
}