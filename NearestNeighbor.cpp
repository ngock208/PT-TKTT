
#include <vector>
#include <climits>
#include "TSP.h"

using namespace std;
using ll = long long;

KetQua nearestNeighbor(
    int n,
    const vector<vector<int>>& d
) {
    vector<bool> visited(n, false);
    vector<int> path;

    int current = 0;
    visited[0] = true;

    ll tong = 0;
    ll soPhepToan = 0; // BO SUNG

    path.push_back(0);

    for (int i = 1; i < n; i++) {
        ll minCost = LLONG_MAX;
        int next = -1;

        for (int j = 1; j < n; j++) {

            if (!visited[j])
                soPhepToan++; // BO SUNG

            if (!visited[j] && d[current][j] < minCost) {
                minCost = d[current][j];
                next = j;
            }
        }

        tong += minCost;
        current = next;
        visited[current] = true;

        path.push_back(current);
    }

    // Quay ve thanh pho 0
    tong += d[current][0];
    path.push_back(0);

    return { tong, path, true, soPhepToan }; // CAP NHAT
}
