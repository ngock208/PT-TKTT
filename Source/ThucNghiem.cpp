
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <filesystem>
#include <iomanip>
#include "TSP.h"

using namespace std;
namespace fs = filesystem;

const vector<string> tenThuatToan = {
    "Brute Force", "Held-Karp", "Branch and Bound",
    "Nearest Neighbor", "2-Opt"
};

// Dem trang thai cac luot chay
int soSuccess = 0;
int soTimeout = 0;
int soError = 0;

// Luu ket qua mot lan chay
struct LanChay {
    KetQua kq;
    double thoiGian = 0;
    string trangThai;
};

// 1. Gioi han kich thuoc cua tung thuat toan
bool choPhepChay(int i, int n) {
    if (i == 0 && n > 12) return false;
    if (i == 1 && n > 20) return false;
    if (i == 2 && n > 12) return false;
    return true;
}

// 2. Chay thuat toan va do thoi gian
LanChay chayThuatToan(int i, int n,
    const vector<vector<int>>& d) {

    LanChay k;

    cout << "Dang chay " << tenThuatToan[i] << "..." << endl;

    auto batDau = chrono::steady_clock::now();

    switch (i) {
    case 0: k.kq = vetCan(n, d); break;
    case 1: k.kq = HeldKarp(n, d); break;
    case 2: k.kq = nhanhCan(n, d, 2); break;
    case 3: k.kq = nearestNeighbor(n, d); break;
    case 4: k.kq = twoOpt(n, d); break;
    }

    auto ketThuc = chrono::steady_clock::now();

    k.thoiGian = chrono::duration<double, milli>(
        ketThuc - batDau).count();

    string loi;

    // Kiem tra trang thai va tinh hop le
    if (!k.kq.hoanThanh)
        k.trangThai = (i == 2) ? "TIMEOUT" : "ERROR";
    else if (!kiemTraKetQua(n, d, k.kq, loi))
        k.trangThai = "ERROR";
    else
        k.trangThai = "SUCCESS";

    // Hien thi ket qua ngay sau khi chay
    cout << "Trang thai: " << k.trangThai << endl;

    if (k.trangThai == "SUCCESS")
        cout << "Chi phi: " << k.kq.chiPhi << endl;

    cout << "So phep toan: " << k.kq.soPhepToan << endl;
    cout << "Thoi gian: " << k.thoiGian << " ms\n\n";

    return k;
}

// 3. Thuc nghiem tren mot bo du lieu
bool thucNghiem(const string& tenFile, const string& loai,
    int soLan, ofstream& csv) {

    int n;
    vector<vector<int>> d;
    string loi;

    if (!docMaTran(tenFile, n, d, loi)) {
        cerr << "Loi du lieu: " << tenFile
            << " - " << loi << endl;
        return false;
    }

    cout << "\n===== " << tenFile << " =====\n";

    for (int lan = 1; lan <= soLan; lan++) {
        cout << "\n--- Lan chay " << lan
            << "/" << soLan << " ---\n";

        vector<LanChay> ketQua(5);
        ll toiUu = -1;
        bool khopToiUu = true;

        // Tinh toi uu cua du lieu dac biet
        if (loai == "uniform")
            toiUu = 10LL * n;

        if (loai == "hard_bnb")
            toiUu = 1LL * (n - 2) * d[0][1]
            + 2LL * d[0][n / 2];

        // Chay cac thuat toan phu hop
        for (int i = 0; i < 5; i++) {
            if (!choPhepChay(i, n)) continue;

            // Du lieu hard_bnb chi khao sat nhanh can
            if (loai == "hard_bnb" && i != 2) continue;

            ketQua[i] = chayThuatToan(i, n, d);

            // Xac dinh toi uu tu thuat toan chinh xac
            if (i < 3 && ketQua[i].trangThai == "SUCCESS") {
                if (toiUu == -1)
                    toiUu = ketQua[i].kq.chiPhi;
                else if (toiUu != ketQua[i].kq.chiPhi)
                    khopToiUu = false;
            }
        }

        // Ghi ket qua vao CSV
        for (int i = 0; i < 5; i++) {
            LanChay& k = ketQua[i];

            if (k.trangThai.empty()) continue;

            // Phat hien ket qua khong nhat quan
            if (k.trangThai == "SUCCESS" &&
                (!khopToiUu ||
                    (toiUu >= 0 && k.kq.chiPhi < toiUu))) {
                k.trangThai = "ERROR";
            }

            // Thong ke trang thai
            if (k.trangThai == "SUCCESS")
                soSuccess++;
            else if (k.trangThai == "TIMEOUT")
                soTimeout++;
            else if (k.trangThai == "ERROR")
                soError++;

            csv << tenThuatToan[i] << "," << loai << ","
                << n << "," << tenFile << "," << lan << ","
                << k.trangThai << "," << k.thoiGian << ","
                << k.kq.soPhepToan << ",";

            if (k.trangThai == "SUCCESS")
                csv << k.kq.chiPhi;

            csv << ",";

            if (toiUu >= 0 && khopToiUu)
                csv << toiUu;

            csv << ",";

            // Tinh ty le sai lech
            if (k.trangThai == "SUCCESS" &&
                toiUu > 0 && khopToiUu) {

                double saiLech =
                    100.0 * (k.kq.chiPhi - toiUu) / toiUu;

                csv << saiLech;
            }

            csv << endl;
        }

        if (!khopToiUu)
            cout << "LOI: Ket qua chinh xac khong khop!\n";
        else if (toiUu >= 0)
            cout << "Chi phi toi uu: " << toiUu << endl;
        else
            cout << "Chua xac dinh duoc toi uu.\n";
    }

    return bool(csv);
}

// 4. Ham main
int main() {
    // 19 muc kich thuoc thuc nghiem
    vector<int> sizes = {
        5, 6, 7, 8, 9, 10, 11, 12,
        14, 16, 18, 20, 50, 100, 200, 300, 500, 700, 1000
    };

    fs::create_directories("results");
    ofstream csv("results/raw_results.csv");

    if (!csv) {
        cerr << "Khong tao duoc file CSV!\n";
        return 1;
    }

    csv << "algorithm,type,n,file,run,status,"
        << "time_ms,operations,cost,optimal_cost,gap_percent\n";

    csv << fixed << setprecision(9);
    cout << fixed << setprecision(6);

    cout << "========== THUC NGHIEM TSP ==========\n";

    int tienDo = 0;

    for (int n : sizes) {
        string s = to_string(n);

        cout << "\n===== TIEN DO "
            << ++tienDo << "/" << sizes.size()
            << " - n = " << n << " =====\n";

        // 5 bo ngau nhien, moi bo chay 1 lan
        for (int lan = 1; lan <= 5; lan++) {
            if (!thucNghiem(
                "tests/random/random_" + s + "_"
                + to_string(lan) + ".txt",
                "random", 1, csv))
                return 1;
        }

        // 1 bo dong nhat, chay 5 lan
        if (!thucNghiem(
            "tests/uniform/uniform_" + s + "_1.txt",
            "uniform", 5, csv))
            return 1;

        // 1 bo bat loi, chay 5 lan cho nhanh can
        if (n <= 12) {
            if (!thucNghiem(
                "tests/hard_bnb/hard_bnb_" + s + "_1.txt",
                "hard_bnb", 5, csv))
                return 1;
        }
    }

    csv.close();

    if (!csv) {
        cerr << "Loi ghi file CSV!\n";
        return 1;
    }

    cout << "\n========== TONG KET THUC NGHIEM ==========\n";
    cout << "So muc kich thuoc: " << sizes.size() << endl;
    cout << "Tong so luot chay: "
        << soSuccess + soTimeout + soError << endl;

    cout << "SUCCESS: " << soSuccess << endl;
    cout << "TIMEOUT: " << soTimeout << endl;
    cout << "ERROR: " << soError << endl;
    cout << "==========================================\n";
    cout << "Da xuat: results/raw_results.csv\n";
    cout << "Duong dan: "
        << fs::absolute("results/raw_results.csv") << endl;

    return 0;
}
