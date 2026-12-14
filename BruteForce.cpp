
#include <vector>
#include <algorithm>
#include <climits>
#include "TSP.h"

using namespace std;

KetQua vetCan(int n, const vector<vector<int>>& d) {
    vector<int> path;

    // Cac thanh pho can tham
    for (int i = 1; i < n; i++)
        path.push_back(i);

    KetQua kq;
    kq.chiPhi = LLONG_MAX;

    do {
        ll tong = 0;
        int current = 0;

        // Tinh chi phi cua hanh trinh
        for (int i : path) {
            tong += d[current][i];
            kq.soPhepToan++;
            current = i;
        }

        // Quay ve thanh pho 0
        tong += d[current][0];
        kq.soPhepToan++;

        // Cap nhat loi giai toi uu
        if (tong < kq.chiPhi) {
            kq.chiPhi = tong;
            kq.duongDi = { 0 };

            for (int i : path)
                kq.duongDi.push_back(i);

            kq.duongDi.push_back(0);
        }

    } while (next_permutation(path.begin(), path.end()));

    return kq;
}
