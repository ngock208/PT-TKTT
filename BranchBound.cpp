
#include <vector>
#include <algorithm>
#include <functional>
#include <chrono>
#include <climits>
#include "TSP.h"

using namespace std;

KetQua nhanhCan(int n, const vector<vector<int>>& d, int gioiHanGiay) {

    const ll INF = 1e15;

    // Gioi han thoi gian chay khi kich thuoc qua lon
    auto thoiDiemBatDau = chrono::steady_clock::now();

    bool hetThoiGian = false;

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
                kq.soPhepToan++; // BO SUNG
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
                        kq.soPhepToan++; // BO SUNG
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

        // Kiem tra gioi han thoi gian
        if (gioiHanGiay > 0) {
            auto thoiGianHienTai = chrono::steady_clock::now();

            auto soGiay = chrono::duration_cast<chrono::seconds>(
                thoiGianHienTai - thoiDiemBatDau
            ).count();

            if (soGiay >= gioiHanGiay) {
                hetThoiGian = true;
                return;
            }
        }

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

            // Dung neu da het thoi gian
            if (hetThoiGian) {
                return;
            }

            if (!visited[i]) {

                visited[i] = true;
                path.push_back(i);

                timKiem(i, count + 1, cost + d[current][i]);

                // Quay lui
                path.pop_back();
                visited[i] = false;

                if (hetThoiGian) {
                    return;
                }
            }
        }
        };

    // Bat dau tu thanh pho 0
    timKiem(0, 1, 0);

    if (hetThoiGian) {
        kq.hoanThanh = false;
        kq.chiPhi = INF;
        kq.duongDi.clear();
    }
    else {
        kq.hoanThanh = true;
        kq.chiPhi = bestCost;
        kq.duongDi = bestPath;
    }

    return kq;
}
