
#pragma once

#include <fstream>
#include <vector>
#include <string>

using namespace std;

using ll = long long;

// Cau truc luu ket qua cua cac thuat toan TSP
struct KetQua {
    ll chiPhi;
    vector<int> duongDi;
};

// Khai bao cac ham thuat toan TSP
KetQua vetCan(int n, const vector<vector<int>>& d);

KetQua HeldKarp(int n, const vector<vector<int>>& d);

KetQua nhanhCan(int n, const vector<vector<int>>& d);

KetQua nearestNeighbor(int n, const vector<vector<int>>& d);

KetQua twoOpt(int n, const vector<vector<int>>& d);

// Ham doc va kiem tra ma tran chi phi
inline bool docMaTran(
    const string& tenFile,
    int& n,
    vector<vector<int>>& d,
    string& loi
) {
    ifstream fin(tenFile);

    // 1. Kiem tra mo file
    if (!fin.is_open()) {
        loi = "Khong the mo file.";
        return false;
    }

    // 2. Doc kich thuoc ma tran
    int kichThuoc;

    if (!(fin >> kichThuoc)) {
        loi = "Khong doc duoc kich thuoc ma tran.";
        return false;
    }

    if (kichThuoc < 2) {
        loi = "So thanh pho phai lon hon hoac bang 2.";
        return false;
    }

    // 3. Khoi tao ma tran
    vector<vector<int>> maTran(
        kichThuoc,
        vector<int>(kichThuoc)
    );

    // 4. Doc toan bo ma tran
    for (int i = 0; i < kichThuoc; i++) {
        for (int j = 0; j < kichThuoc; j++) {

            if (!(fin >> maTran[i][j])) {
                loi = "Ma tran bi thieu phan tu hoac co du lieu khong phai so.";
                return false;
            }

            if (maTran[i][j] < 0) {
                loi = "Trong so khong duoc am.";
                return false;
            }

            if (i == j && maTran[i][j] != 0) {
                loi = "Cac phan tu tren duong cheo chinh phai bang 0.";
                return false;
            }
        }
    }

    // 5. Kiem tra tinh doi xung
    for (int i = 0; i < kichThuoc; i++) {
        for (int j = i + 1; j < kichThuoc; j++) {

            if (maTran[i][j] != maTran[j][i]) {
                loi = "Ma tran khong doi xung, khong phai du lieu STSP.";
                return false;
            }
        }
    }

    // 6. Kiem tra du lieu thua
    string duLieuThua;

    if (fin >> duLieuThua) {
        loi = "File chua du lieu thua sau ma tran.";
        return false;
    }

    // 7. Gan du lieu neu tat ca kiem tra deu hop le
    n = kichThuoc;
    d = maTran;

    loi = "";

    return true;
}
