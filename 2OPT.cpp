
#include <vector>
#include <algorithm>
#include "TSP.h"

using namespace std;

KetQua twoOpt(int n, const vector<vector<int>>& d) {
    vector<int> path(n);
    ll bestCost = 0;
    ll soPhepToan = 0; // BO SUNG

    // Khoi tao lo trinh ban dau
    for (int i = 0; i < n; i++) {
        path[i] = i;
        bestCost += d[i][(i + 1) % n];
    }

    bool improved = true;

    while (improved) {
        improved = false;

        for (int i = 0; i < n - 1; i++) {
            for (int k = i + 2; k < n; k++) {

                if (i == 0 && k == n - 1)
                    continue;

                int next = (k + 1) % n;

                ll lengthDelta =
                    -(ll)d[path[i]][path[i + 1]]
                    - d[path[k]][path[next]]
                    + d[path[i]][path[k]]
                    + d[path[i + 1]][path[next]];

                soPhepToan++; // BO SUNG

                if (lengthDelta < 0) {
                    reverse(
                        path.begin() + i + 1,
                        path.begin() + k + 1
                    );

                    bestCost += lengthDelta;
                    improved = true;
                }
            }
        }
    }

    // Them thanh pho xuat phat vao cuoi hanh trinh
    path.push_back(0);

    return { bestCost, path, true, soPhepToan }; // CAP NHAT
}
