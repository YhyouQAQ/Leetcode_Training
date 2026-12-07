#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    for(int i = 0; i < t; i++) {
        int n, q;
        cin >> n >> q;
        vector<int> board(n);
        int exist = 0;
        vector<int> history;
        for(int i = 0; i < q; i++) {
            int ch;
            cin >> ch;
            switch(ch) {
                case 1:
                    int q;
                    cin >> q;
                    board[q-1]++;
                    if(board[q-1] == 1) exist++;
                    history.push_back(q-1);
                    break;
                case 2:
                    if(history.empty()) {break;}
                    board[history.back()]--;
                    if(board[history.back()] == 0) exist--;
                    history.pop_back();
                    break;
                case 3:
                    cout << exist << '\n';
                    break;
            }
        }
    }
}