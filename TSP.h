
#pragma once

#include <fstream>
#include <vector>
#include <string>
#include <utility>

using namespace std;
using ll = long long;

constexpr int MAX_N = 1000;

// Cau truc ket qua chung
struct KetQua {
    ll chiPhi = 0;
    vector<int> duongDi;
    bool hoanThanh = true;
    ll soPhepToan = 0;
};

// Khai bao 5 thuat toan
KetQua vetCan(int n, const vector<vector<int>>& d);
KetQua HeldKarp(int n, const vector<vector<int>>& d);
KetQua nhanhCan(int n, const vector<vector<int>>& d, int gioiHanGiay = 0);
KetQua nearestNeighbor(int n, const vector<vector<int>>& d);
KetQua twoOpt(int n, const vector<vector<int>>& d);

// Doc va kiem tra du lieu
inline bool docMaTran(const string& tenFile, int& n,
    vector<vector<int>>& d, string& loi) {

    n = 0;
    d.clear();
    loi.clear();

    ifstream fin(tenFile);

    if (!fin) {
        loi = "Khong the mo file.";
        return false;
    }

    int kichThuoc;
    if (!(fin >> kichThuoc)) {
        loi = "Khong doc duoc kich thuoc ma tran.";
        return false;
    }

    if (kichThuoc < 2 || kichThuoc > MAX_N) {
        loi = "So thanh pho khong hop le.";
        return false;
    }

    vector<vector<int>> a(kichThuoc, vector<int>(kichThuoc));

    for (int i = 0; i < kichThuoc; i++) {
        for (int j = 0; j < kichThuoc; j++) {

            if (!(fin >> a[i][j])) {
                loi = "Thieu phan tu hoac du lieu khong phai so.";
                return false;
            }

            if (a[i][j] < 0) {
                loi = "Trong so khong duoc am.";
                return false;
            }

            if (i == j && a[i][j] != 0) {
                loi = "Duong cheo chinh phai bang 0.";
                return false;
            }

            if (j < i && a[i][j] != a[j][i]) {
                loi = "Ma tran khong doi xung.";
                return false;
            }
        }
    }

    string thua;
    if (fin >> thua) {
        loi = "File chua du lieu thua.";
        return false;
    }

    n = kichThuoc;
    d = move(a);
    return true;
}

// Kiem tra hanh trinh va chi phi
// Ma tran d phai duoc kiem tra hop le truoc.
inline bool kiemTraKetQua(int n,
    const vector<vector<int>>& d,
    const KetQua& kq, string& loi) {

    loi.clear();
    const auto& path = kq.duongDi;

    if (n < 2 || n > MAX_N ||
        path.size() != static_cast<size_t>(n + 1) ||
        path.front() != 0 || path.back() != 0) {
        loi = "Hanh trinh khong hop le.";
        return false;
    }

    vector<bool> visited(n, false);
    ll tong = 0;

    for (int i = 0; i < n; i++) {
        int u = path[i];

        if (u < 0 || u >= n || visited[u]) {
            loi = "Thanh pho bi lap hoac khong hop le.";
            return false;
        }

        visited[u] = true;
    }

    for (int i = 0; i < n; i++)
        tong += d[path[i]][path[i + 1]];

    if (tong != kq.chiPhi) {
        loi = "Chi phi khong khop voi hanh trinh.";
        return false;
    }

    return true;
}
