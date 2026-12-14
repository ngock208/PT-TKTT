
#include <vector>
#include <algorithm>
#include "TSP.h"

using namespace std;

// Hang so vo cung
const long long INF = 1e18;

// THUAT TOAN QUY HOACH DONG HELD-KARP
KetQua HeldKarp(int n, const vector<vector<int>>& d) {

    KetQua kq;
    kq.chiPhi = INF;

    // Held-Karp chi xu ly toi da 20 thanh pho
    if (n < 2 || n > 20) {
        kq.hoanThanh = false; // BO SUNG
        return kq;
    }

    int FULL = (1 << n) - 1;

    vector<vector<long long>> dp(
        1 << n, vector<long long>(n, INF)
    );

    // Luu thanh pho truoc do de truy vet duong di
    vector<vector<int>> truoc(
        1 << n, vector<int>(n, -1)
    );

    // Bat dau tai thanh pho 0
    dp[1][0] = 0;

    for (int mask = 1; mask <= FULL; mask++) {

        for (int u = 0; u < n; u++) {

            if (!(mask & (1 << u))) continue;
            if (dp[mask][u] == INF) continue;

            for (int v = 0; v < n; v++) {

                if (mask & (1 << v)) continue;

                int newMask = mask | (1 << v);

                long long cost = dp[mask][u] + d[u][v];
                kq.soPhepToan++; // BO SUNG

                if (cost < dp[newMask][v]) {
                    dp[newMask][v] = cost;
                    truoc[newMask][v] = u;
                }
            }
        }
    }

    // Tim thanh pho ket thuc co chi phi nho nhat
    int cuoi = -1;

    for (int i = 1; i < n; i++) {

        long long cost = dp[FULL][i] + d[i][0];
        kq.soPhepToan++; // BO SUNG

        if (cost < kq.chiPhi) {
            kq.chiPhi = cost;
            cuoi = i;
        }
    }

    // Truy vet duong di
    if (cuoi == -1) {
        kq.hoanThanh = false; // BO SUNG
        return kq;
    }

    vector<int> duongDi;
    int mask = FULL;
    int current = cuoi;

    while (current != 0) {

        duongDi.push_back(current);

        int previous = truoc[mask][current];

        mask ^= (1 << current);
        current = previous;
    }

    duongDi.push_back(0);

    // Dao nguoc de duong di bat dau tu thanh pho 0
    reverse(duongDi.begin(), duongDi.end());

    // Quay tro lai thanh pho 0
    duongDi.push_back(0);

    kq.duongDi = duongDi;

    return kq;
}
