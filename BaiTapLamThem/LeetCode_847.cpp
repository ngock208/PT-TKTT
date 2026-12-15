#include <iostream>
#include <vector>
#include <queue>
#include <utility>

using namespace std;

class Solution {
public:
    int shortestPathLength(vector<vector<int>>& graph) {
        int n = static_cast<int>(graph.size());

        // Trang thai da tham tat ca cac dinh
        int FULL = (1 << n) - 1;

        // Hang doi luu (dinh hien tai, mask)
        queue<pair<int, int>> q;

        // Danh dau cac trang thai da duyet
        vector<vector<bool>> visited(
            n, vector<bool>(1 << n, false)
        );

        // BFS da nguon
        for (int i = 0; i < n; i++) {
            int mask = 1 << i;

            q.push({ i, mask });
            visited[i][mask] = true;
        }

        int buoc = 0;

        // Duyet BFS theo tung muc
        while (!q.empty()) {
            int soTrangThai = static_cast<int>(q.size());

            for (int i = 0; i < soTrangThai; i++) {
                int u = q.front().first;
                int mask = q.front().second;

                q.pop();

                // Da tham tat ca cac dinh
                if (mask == FULL)
                    return buoc;

                // Duyet cac dinh ke
                for (int v : graph[u]) {
                    int newMask = mask | (1 << v);

                    if (!visited[v][newMask]) {
                        visited[v][newMask] = true;
                        q.push({ v, newMask });
                    }
                }
            }

            buoc++;
        }

        return -1;
    }
};

int main() {
    Solution s;

    // test 1
    vector<vector<int>> graph1 = {
        { 1, 2, 3 },
        { 0 },
        { 0 },
        { 0 }
    };

    cout << "===== LEETCODE 847 =====\n";

    cout << "Test 1: "
        << s.shortestPathLength(graph1) << endl;

    // test 2
    vector<vector<int>> graph2 = {
        { 1 },
        { 0, 2, 4 },
        { 1, 3, 4 },
        { 2 },
        { 1, 2 }
    };

    cout << "Test 2: "
        << s.shortestPathLength(graph2) << endl;

    //test 3: Chi co mot dinh
    vector<vector<int>> graph3 = {
        {}
    };

    cout << "Test 3: "
        << s.shortestPathLength(graph3) << endl;

    return 0;
}
