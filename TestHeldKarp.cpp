
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <string>
#include <cmath>
#include <iomanip>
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

        if (cost < kq.chiPhi) {
            kq.chiPhi = cost;
            cuoi = i;
        }
    }

    // Truy vet duong di
    if (cuoi == -1) {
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


// HAM MAIN

int main() {

    vector<int> sizes = {
        5, 6, 8, 10, 12, 14, 16, 18, 20
    };

    vector<vector<int>> khoangCach;
    
    ofstream csv("testTSP/KetQua_HeldKarp.csv");

    if (!csv.is_open()) {
        cout << "Khong tao duoc file CSV!" << endl;
        return 1;
    }

    csv << "LoaiDuLieu,n,lan,chiPhi,thoiGian_ms,trungBinh_ms,doLechChuan_ms\n";

    cout << "========== THUC NGHIEM HELD-KARP ==========" << endl;

    for (int n : sizes) {

        double tongThoiGian = 0;
        int soLanThanhCong = 0;
        vector<double> thoiGianCacLan;

        cout << "\nSo thanh pho: " << n << endl;

        for (int lan = 1; lan <= 5; lan++) {

            string tenFile = "testTSP/tsp_"
                + to_string(n) + "_"
                + to_string(lan) + ".txt";

            int kichThuoc;
            string loi;

            if (!docMaTran(tenFile, kichThuoc, khoangCach, loi)) {
                cout << "Du lieu khong hop le: " << tenFile << endl;
                cout << "Ly do: " << loi << endl;
                continue;
            }

            if (kichThuoc != n) {
                cout << "Kich thuoc ma tran khong khop!" << endl;
                continue;
            }

            //Co the bo 
            if (kichThuoc > 20) {
                cout << "Bo qua vi Held-Karp chi xu ly toi da 20 thanh pho."
                    << endl;
                continue;
            }

            auto batDau = chrono::steady_clock::now();

            KetQua ketQua = HeldKarp(n, khoangCach);

            auto ketThuc = chrono::steady_clock::now();

            chrono::duration<double, milli> thoiGian =
                ketThuc - batDau;

            tongThoiGian += thoiGian.count();
            thoiGianCacLan.push_back(thoiGian.count());

            soLanThanhCong++;
            //
            csv << "LanChay,"
                << n << ","
                << lan << ","
                << ketQua.chiPhi << ","
                << fixed << setprecision(6)
                << thoiGian.count()
                << ",,\n";
            //
            cout << "Lan " << lan
                << " | Chi phi: " << ketQua.chiPhi
                << " | Thoi gian: " << thoiGian.count()
                << " ms" << endl;

            cout << "Duong di: ";

            for (int i = 0; i < (int)ketQua.duongDi.size(); i++) {
                cout << ketQua.duongDi[i];

                if (i < (int)ketQua.duongDi.size() - 1) {
                    cout << " -> ";
                }
            }

            cout << endl;
        }

        if (soLanThanhCong > 0) {

            double trungBinh = tongThoiGian / soLanThanhCong;

            double tongBinhPhuong = 0;

            for (double t : thoiGianCacLan) {
                tongBinhPhuong += (t - trungBinh) * (t - trungBinh);
            }

            double doLechChuan = 0;

            if (soLanThanhCong > 1) {
                doLechChuan = sqrt(tongBinhPhuong / (soLanThanhCong - 1));
            }

            cout << "Thoi gian trung binh: "
                << trungBinh << " ms" << endl;

            cout << "Do lech chuan: "
                << doLechChuan << " ms" << endl;

            csv << "ThongKe,"
                << n << ",,,,"
                << fixed << setprecision(6)
                << trungBinh << ","
                << doLechChuan << "\n";
        }
    }
    csv.close();
    return 0;
}
