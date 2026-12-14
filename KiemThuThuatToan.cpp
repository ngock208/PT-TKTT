
#include <iostream>
#include <vector>
#include <string>
#include "TSP.h"

using namespace std;

int tongPass = 0, tongFail = 0, tongTimeout = 0;

// Kiem tra ket qua cua mot thuat toan
void kiemThu(const string& ten, int n,
    const vector<vector<int>>& d,
    const KetQua& kq, ll toiUu, bool chinhXac) {

    string loi;

    if (!kq.hoanThanh) {
        cout << "[CHUA HOAN THANH] " << ten << endl;
        tongTimeout++;
        return;
    }

    bool pass = kiemTraKetQua(n, d, kq, loi);

    // Thuat toan chinh xac phai bang toi uu
    if (pass && chinhXac && kq.chiPhi != toiUu) {
        pass = false;
        loi = "Chi phi khong bang toi uu.";
    }

    // Thuat toan gan dung khong the nho hon toi uu
    if (pass && kq.chiPhi < toiUu) {
        pass = false;
        loi = "Chi phi nho hon toi uu.";
    }

    if (pass) {
        cout << "[PASS] ";
        tongPass++;
    }
    else {
        cout << "[FAIL] ";
        tongFail++;
    }

    cout << ten
        << " | Chi phi: " << kq.chiPhi
        << " | So phep toan: " << kq.soPhepToan;

    if (!loi.empty())
        cout << " | " << loi;

    cout << endl;
}

// Kiem thu ca 5 thuat toan tren mot bo du lieu
void kiemThuBoDuLieu(const string& tenFile, ll dapAn = -1) {
    int n;
    vector<vector<int>> d;
    string loi;

    cout << "\n===== " << tenFile << " =====\n";

    if (!docMaTran(tenFile, n, d, loi)) {
        cout << "[FAIL] " << loi << endl;
        tongFail++;
        return;
    }

    // Dung vet can de tim chi phi toi uu
    KetQua bf = vetCan(n, d);

    // Kiem tra loi giai tham chieu
    if (!bf.hoanThanh || !kiemTraKetQua(n, d, bf, loi)) {
        cout << "[FAIL] Ket qua vet can khong hop le.\n";
        tongFail++;
        return;
    }

    // Neu co dap an biet truoc thi su dung dap an
    ll toiUu = bf.chiPhi;

    if (dapAn != -1)
        toiUu = dapAn;

    cout << "So thanh pho: " << n << endl;
    cout << "Chi phi toi uu tham chieu: " << toiUu << endl;

    kiemThu("Brute Force", n, d, bf, toiUu, true);

    kiemThu("Held-Karp", n, d,
        HeldKarp(n, d), toiUu, true);

    kiemThu("Branch and Bound", n, d,
        nhanhCan(n, d, 10), toiUu, true);

    kiemThu("Nearest Neighbor", n, d,
        nearestNeighbor(n, d), toiUu, false);

    kiemThu("2-Opt", n, d,
        twoOpt(n, d), toiUu, false);
}

int main() {
    cout << "========== KIEM THU THUAT TOAN ==========\n";

    // 1. Kiem thu voi dap an biet truoc
    kiemThuBoDuLieu("tests/known/known_2_01.txt", 14);
    kiemThuBoDuLieu("tests/known/known_3_01.txt", 45);
    kiemThuBoDuLieu("tests/known/known_4_01.txt", 80);
    kiemThuBoDuLieu("tests/known/known_5_01.txt", 50);

    // 2. Kiem thu cheo tren du lieu ngau nhien
    for (int n = 5; n <= 10; n++) {
        for (int lan = 1; lan <= 5; lan++) {
            string tenFile = "tests/random/random_"
                + to_string(n) + "_"
                + to_string(lan) + ".txt";

            kiemThuBoDuLieu(tenFile);
        }
    }

    // 3. Kiem thu du lieu dac biet
    for (int n = 5; n <= 10; n++) {
        kiemThuBoDuLieu("tests/uniform/uniform_"
            + to_string(n) + "_1.txt", 10LL * n);

        kiemThuBoDuLieu("tests/hard_bnb/hard_bnb_"
            + to_string(n) + "_1.txt");
    }

    // 4. Tong ket
    cout << "\n========== TONG KET ==========\n";
    cout << "PASS: " << tongPass << endl;
    cout << "FAIL: " << tongFail << endl;
    cout << "CHUA HOAN THANH: " << tongTimeout << endl;

    if (tongFail == 0 && tongTimeout == 0) {
        cout << "Tat ca kiem thu deu thanh cong!\n";
        return 0;
    }

    cout << "Can kiem tra lai ket qua!\n";
    return 1;
}
