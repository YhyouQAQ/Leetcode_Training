#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    while(t--) {
        int n, m;
        cin >> n >> m;
        vector<vector<int>> routes(m);
        vector<vector<int>> belong(n + 1);

        for(int i = 0; i < m; i++) {
            int c;
            cin >> c;
            routes[i].resize(c);
            for(int j = 0; j < c; j++) {
                int a; cin >> a;
                routes[i][j] = a;
                belong[a].push_back(i);
            }
        }

        vector<int> dist(n + 1, -1);
        int s, e;
        cin >> s >> e;
        dist[s] = 0;
        queue<int> q;
        q.push(s);
        vector<char> line_used(m, 0);

        while(!q.empty()) {
            int u = q.front();
            q.pop();

            for(int line : belong[u]) {
                if (line_used[line]) continue;
                line_used[line] = 1;
                for(int v : routes[line]) {
                    if (dist[v] == -1) {
                        dist[v] = dist[u] + 1;
                        q.push(v);
                    }
                }
            }
        }

        cout << dist[e] << '\n';
    }
}