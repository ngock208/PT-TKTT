#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <filesystem>
#include <algorithm>
#include "TSP.h"

using namespace std;
namespace fs = filesystem;

// Ten 5 thuat toan
const vector<string> tenThuatToan = {
    "Brute Force",
    "Held-Karp",
    "Branch and Bound",
    "Nearest Neighbor",
    "2-Opt"
};

// Chay thuat toan theo lua chon
KetQua chayThuatToan(int chon, int n,
    const vector<vector<int>>& d) {

    switch (chon) {
    case 1: return vetCan(n, d);
    case 2: return HeldKarp(n, d);
    case 3: return nhanhCan(n, d, 30);
    case 4: return nearestNeighbor(n, d);
    case 5: return twoOpt(n, d);
    }

    return {};
}

// Kiem tra gioi han kich thuoc
bool choPhepChay(int chon, int n) {
    if (chon == 1 && n > 12)
        return false;

    if (chon == 2 && n > 20)
        return false;

    if (chon == 3 && n > 12)
        return false;

    return true;
}

// Chon file du lieu
string chonDuLieu() {
    vector<string> cacLoai = {
        "random", "uniform", "hard_bnb", "known", "invalid"
    };

    cout << "\n===== CHON LOAI DU LIEU =====\n";

    for (int i = 0; i < cacLoai.size(); i++)
        cout << i + 1 << ". " << cacLoai[i] << endl;

    cout << "0. Thoat\n";
    cout << "Nhap lua chon: ";

    int chon;
    if (!(cin >> chon)) return "";

    if (chon == 0)
        return "";

    if (chon < 1 || chon > cacLoai.size()) {
        cout << "Lua chon khong hop le.\n";
        return "QUAY_LAI";
    }

    string thuMuc = "tests/" + cacLoai[chon - 1];

    if (!fs::is_directory(thuMuc)) {
        cout << "Khong tim thay thu muc du lieu.\n";
        return "QUAY_LAI";
    }

    vector<string> danhSach;

    for (const auto& file : fs::directory_iterator(thuMuc)) {
        if (file.is_regular_file() &&
            file.path().extension() == ".txt")
            danhSach.push_back(file.path().string());
    }

    sort(danhSach.begin(), danhSach.end());

    cout << "\n===== CHON BO DU LIEU =====\n";

    for (int i = 0; i < danhSach.size(); i++)
        cout << i + 1 << ". "
        << fs::path(danhSach[i]).filename().string()
        << endl;

    cout << "0. Quay lai\n";
    cout << "Nhap lua chon: ";

    if (!(cin >> chon)) return "";

    // Quay lai menu chon loai du lieu
    if (chon == 0)
        return "QUAY_LAI";

    if (chon < 1 || chon > danhSach.size()) {
        cout << "Lua chon khong hop le.\n";
        return "QUAY_LAI";
    }

    return danhSach[chon - 1];
}

// Hien thi ket qua cua mot thuat toan
void hienThiKetQua(const KetQua& kq, double thoiGian) {
    cout << "Chi phi: " << kq.chiPhi << endl;
    cout << "So phep toan: " << kq.soPhepToan << endl;
    cout << "Thoi gian: " << fixed << setprecision(6)
        << thoiGian << " ms\n";

    cout << "Duong di: ";

    for (int i = 0; i < kq.duongDi.size(); i++) {
        cout << kq.duongDi[i];

        if (i < kq.duongDi.size() - 1)
            cout << " -> ";
    }

    cout << endl;
}

// Xac dinh chi phi toi uu cua bo test dac biet
ll layToiUu(const string& tenFile, int n,
    const vector<vector<int>>& d) {

    string loai = fs::path(tenFile)
        .parent_path().filename().string();

    string ten = fs::path(tenFile).filename().string();

    // Du lieu dong nhat
    if (loai == "uniform")
        return 10LL * n;

    // Du lieu hai nhom bat loi cho nhanh can
    if (loai == "hard_bnb")
        return 1LL * (n - 2) * d[0][1]
        + 2LL * d[0][n / 2];

    // Du lieu co dap an biet truoc
    if (loai == "known") {
        if (ten == "known_2_01.txt") return 14;
        if (ten == "known_3_01.txt") return 45;
        if (ten == "known_4_01.txt") return 80;
        if (ten == "known_5_01.txt") return 50;
    }

    // Chua xac dinh duoc toi uu
    return -1;
}

int main() {
    while (true) {
        string tenFile = chonDuLieu();

        if (tenFile.empty())
            break;

        if (tenFile == "QUAY_LAI")
            continue;

        int n;
        vector<vector<int>> d;
        string loi;

        cout << "\nFile: " << tenFile << endl;

        // Doc va kiem tra du lieu
        if (!docMaTran(tenFile, n, d, loi)) {
            cout << "DU LIEU KHONG HOP LE!\n";
            cout << "Ly do: " << loi << endl;
            continue;
        }

        cout << "So thanh pho: " << n << endl;

        // Chi hien thi ma tran kich thuoc nho
        if (n <= 20) {
            cout << "\n===== MA TRAN KHOANG CACH =====\n";

            for (const auto& hang : d) {
                for (int x : hang)
                    cout << x << "\t";
                cout << endl;
            }
        }

        // Menu chon thuat toan
        cout << "\n===== CHON THUAT TOAN =====\n";

        for (int i = 0; i < 5; i++)
            cout << i + 1 << ". " << tenThuatToan[i] << endl;

        cout << "6. Chay ca 5 thuat toan\n";
        cout << "0. Quay lai\n";
        cout << "Nhap lua chon: ";

        int chon;
        if (!(cin >> chon)) break;

        if (chon == 0) continue;

        if (chon < 1 || chon > 6) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        vector<KetQua> ketQua(5);
        vector<bool> thanhCong(5, false);

        ll toiUu = layToiUu(tenFile, n, d);
        bool khopToiUu = true;

        // Chay thuat toan duoc chon
        for (int i = 1; i <= 5; i++) {
            if (chon != 6 && chon != i)
                continue;

            cout << "\n===== "
                << tenThuatToan[i - 1] << " =====\n";

            if (!choPhepChay(i, n)) {
                cout << "Bo qua: Kich thuoc qua lon.\n";
                continue;
            }

            // Do thoi gian thuc thi
            auto batDau = chrono::steady_clock::now();

            KetQua kq = chayThuatToan(i, n, d);

            auto ketThuc = chrono::steady_clock::now();

            double thoiGian = chrono::duration<double, milli>(
                ketThuc - batDau).count();

            if (!kq.hoanThanh) {
                cout << "Thuat toan chua hoan thanh.\n";
                cout << "Thoi gian: " << thoiGian << " ms\n";
                continue;
            }

            // Kiem tra ket qua
            if (!kiemTraKetQua(n, d, kq, loi)) {
                cout << "Ket qua khong hop le: " << loi << endl;
                continue;
            }

            hienThiKetQua(kq, thoiGian);

            ketQua[i - 1] = kq;
            thanhCong[i - 1] = true;

            // Lay va doi chieu chi phi toi uu
            if (i <= 3) {
                if (toiUu == -1)
                    toiUu = kq.chiPhi;
                else if (toiUu != kq.chiPhi)
                    khopToiUu = false;
            }
        }

        // So sanh chat luong loi giai
        if (chon == 6) {
            cout << "\n===== SO SANH CHAT LUONG =====\n";

            if (!khopToiUu) {
                cout << "Loi: Ket qua toi uu khong nhat quan.\n";
            }
            else if (toiUu == -1) {
                cout << "Chua xac dinh duoc chi phi toi uu.\n";
            }
            else {
                cout << "Chi phi toi uu: " << toiUu << endl;

                for (int i = 0; i < 5; i++) {
                    if (!thanhCong[i]) continue;

                    cout << tenThuatToan[i]
                        << " | Chi phi: " << ketQua[i].chiPhi;

                    if (ketQua[i].chiPhi < toiUu) {
                        cout << " | Loi: Nho hon toi uu";
                    }
                    else if (toiUu > 0) {
                        double saiLech =
                            100.0 * (ketQua[i].chiPhi - toiUu)
                            / toiUu;

                        cout << " | Sai lech: "
                            << setprecision(2)
                            << saiLech << "%";
                    }
                    else if (ketQua[i].chiPhi == 0) {
                        cout << " | Sai lech: 0% (bang toi uu)";
                    }
                    else {
                        cout << " | Khong tinh duoc % sai lech";
                    }

                    cout << endl;
                }
            }
        }

        cout << "\n===== KET THUC =====\n";
    }

    cout << "Ket thuc chuong trinh!\n";
    return 0;
}
