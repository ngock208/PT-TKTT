
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <functional>
#include "TSP.h"

using namespace std;

#include <functional>

KetQua nhanhCan(int n, const vector<vector<int>>& d) {

    const ll INF = 1e15;

    KetQua kq;
    kq.chiPhi = INF;

    vector<bool> visited(n, false);
    vector<int> path;
    vector<int> bestPath;

    ll bestCost = INF;

    visited[0] = true;
    path.push_back(0);

    // Ham tinh can duoi
    auto tinhCan = [&](int current, ll cost) {

        ll bound = cost;
        ll minCurrent = INF;

        // Tim canh nho nhat tu thanh pho hien tai
        // den mot thanh pho chua tham
        for (int j = 0; j < n; j++) {
            if (!visited[j]) {
                minCurrent = min(minCurrent, (ll)d[current][j]);
            }
        }

        if (minCurrent == INF) {
            return INF;
        }

        bound += minCurrent;

        // Tim canh nho nhat di ra tu moi thanh pho chua tham
        for (int i = 0; i < n; i++) {

            if (!visited[i]) {

                ll minOut = INF;

                for (int j = 0; j < n; j++) {
                    if (i != j) {
                        minOut = min(minOut, (ll)d[i][j]);
                    }
                }

                if (minOut == INF) {
                    return INF;
                }

                bound += minOut;
            }
        }

        return bound;
        };

    // Ham de quy nhanh can
    function<void(int, int, ll)> timKiem =
        [&](int current, int count, ll cost) {

        // Da tham het cac thanh pho
        if (count == n) {

            ll total = cost + d[current][0];

            if (total < bestCost) {
                bestCost = total;
                bestPath = path;
                bestPath.push_back(0);
            }

            return;
        }

        // Tinh can duoi
        ll bound = tinhCan(current, cost);

        // Cat nhanh neu can duoi khong tot hon loi giai hien tai
        if (bound >= bestCost) {
            return;
        }

        // Thu cac thanh pho chua tham
        for (int i = 0; i < n; i++) {

            if (!visited[i]) {

                visited[i] = true;
                path.push_back(i);

                timKiem(i, count + 1, cost + d[current][i]);

                // Quay lui
                path.pop_back();
                visited[i] = false;
            }
        }
        };

    // Bat dau tu thanh pho 0
    timKiem(0, 1, 0);

    kq.chiPhi = bestCost;
    kq.duongDi = bestPath;

    return kq;
}

// Ham main
int main() {

    vector<int> kichThuoc = { 5, 6, 8, 10, 12 };

    int tongFile = 0;
    int docThanhCong = 0;
    int docThatBai = 0;
    int daChay = 0;

    for (int nDuKien : kichThuoc) {

        for (int lan = 1; lan <= 5; lan++) {

            tongFile++;

            string tenFile = "testTSP/tsp_" +
                to_string(nDuKien) + "_" +
                to_string(lan) + ".txt";

            cout << "\nFile: " << tenFile << endl;

            int n;
            vector<vector<int>> d;
            string loi;

            if (!docMaTran(tenFile, n, d, loi)) {
                cout << "Doc that bai: " << loi << endl;
                docThatBai++;
                continue;
            }

            if (n != nDuKien) {
                cout << "Sai kich thuoc ma tran!\n";
                docThatBai++;
                continue;
            }

            docThanhCong++;

            cout << "So thanh pho: " << n << endl;

            KetQua kq = nhanhCan(n, d);

            cout << "Chi phi toi uu: " << kq.chiPhi << endl;

            cout << "Duong di: ";

            for (int i = 0; i < (int)kq.duongDi.size(); i++) {

                cout << kq.duongDi[i];

                if (i < (int)kq.duongDi.size() - 1) {
                    cout << " -> ";
                }
            }

            cout << endl;
            cout << "-----------------------------\n";

            daChay++;
        }
    }

    cout << "\n========== TONG KET ==========\n";
    cout << "Tong so file: " << tongFile << endl;
    cout << "Doc thanh cong: " << docThanhCong << endl;
    cout << "Doc that bai: " << docThatBai << endl;
    cout << "Da chay Branch and Bound: " << daChay << endl;

    return 0;
}
