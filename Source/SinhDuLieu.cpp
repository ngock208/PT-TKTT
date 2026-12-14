
#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <filesystem>
#include <cmath>
#include <string>
#include <utility>

using namespace std;
namespace fs = filesystem;

using MaTran = vector<vector<int>>;

mt19937 boSinhSo(42);

// Sinh so nguyen ngau nhien trong doan [a, b]
int sinhSo(int a, int b) {
    uniform_int_distribution<int> phanPhoi(a, b);
    return phanPhoi(boSinhSo);
}

// 1. Sinh du lieu ngau nhien Manhattan
MaTran sinhNgauNhien(int n) {
    vector<pair<int, int>> city(n);
    MaTran d(n, vector<int>(n, 0));

    for (int i = 0; i < n; i++) {
        city[i].first = sinhSo(0, 10000);
        city[i].second = sinhSo(0, 10000);
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            d[i][j] = abs(city[i].first - city[j].first)
                + abs(city[i].second - city[j].second);

            d[j][i] = d[i][j];
        }
    }
    return d;
}

// 2. Sinh du lieu dong nhat
MaTran sinhDongNhat(int n) {
    MaTran d(n, vector<int>(n, 10));

    for (int i = 0; i < n; i++)
        d[i][i] = 0;

    return d;
}

// 3. Sinh du lieu bat loi cho nhanh can
MaTran sinhBatLoiNhanhCan(int n) {
    MaTran d(n, vector<int>(n, 0));

    int moc = n / 2;
    int trongNhom = sinhSo(1, 10);
    int khacNhom = sinhSo(1000, 2000);

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {

            bool cungNhom =
                (i < moc && j < moc) ||
                (i >= moc && j >= moc);

            if (cungNhom)
                d[i][j] = trongNhom;
            else
                d[i][j] = khacNhom;

            d[j][i] = d[i][j];
        }
    }
    return d;
}

// 4. Ghi ma tran ra file
bool ghiFile(const string& tenFile, const MaTran& d) {
    ofstream file(tenFile);

    if (!file) {
        cerr << "Loi tao file: " << tenFile << endl;
        return false;
    }

    file << d.size() << '\n';

    for (const auto& hang : d) {
        for (int x : hang)
            file << x << " ";
        file << '\n';
    }

    file.close();
    return bool(file);
}

// 5. Sinh du lieu co dap an biet truoc
int sinhDuLieuBietDapAn() {
    int dem = 0;

    // Chi phi toi uu = 14
    dem += ghiFile("tests/known/known_2_01.txt",
        { { 0, 7 },{ 7, 0 } });

    // Chi phi toi uu = 45
    dem += ghiFile("tests/known/known_3_01.txt",
        { { 0, 10, 15 },
         { 10, 0, 20 },
         { 15, 20, 0 } });

    // Chi phi toi uu = 80
    dem += ghiFile("tests/known/known_4_01.txt",
        { { 0, 10, 15, 20 },
         { 10, 0, 35, 25 },
         { 15, 35, 0, 30 },
         { 20, 25, 30, 0 } });

    // Chi phi toi uu = 50
    dem += ghiFile("tests/known/known_5_01.txt",
        sinhDongNhat(5));

    return dem;
}

// 6. Sinh 10 bo du lieu khong hop le
int sinhDuLieuLoi() {
    vector<string> noiDung = {
        "0\n",                              // n = 0
        "-3\n",                             // n am
        "1\n0\n",                           // n = 1
        "3\n0 10 20\n10 0 30\n20 30\n",      // Thieu phan tu
        "3\n0 10 20\n10 0 30\n20 30 0\n50",  // Thua phan tu
        "3\n0 -10 20\n-10 0 30\n20 30 0",    // Trong so am
        "3\n5 10 20\n10 0 30\n20 30 0",      // Sai duong cheo
        "3\n0 10 20\n15 0 30\n20 30 0",      // Khong doi xung
        "3\n0 A 20\n10 0 30\n20 30 0",       // Khong phai so
        ""                                  // File rong
    };

    int dem = 0;

    for (int i = 0; i < 10; i++) {
        string stt = to_string(i + 1);
        if (i < 9) stt = "0" + stt;

        string tenFile = "tests/invalid/loi_" + stt + ".txt";
        ofstream file(tenFile);

        if (!file) {
            cerr << "Loi tao file: " << tenFile << endl;
            continue;
        }

        file << noiDung[i];
        file.close();

        if (file) dem++;
    }
    return dem;
}

// 7. Ham main
int main() {
    vector<int> sizes = {
        5, 6, 7, 8, 9, 10, 11, 12,
        14, 16, 18, 20,
        50, 100, 200, 300, 500, 700, 1000
    };

    // Tao thu muc chua du lieu
    for (string loai : {
        "random", "uniform", "hard_bnb", "known", "invalid"
    }) {
        fs::create_directories("tests/" + loai);
    }

    int demRandom = 0, demUniform = 0, demHard = 0;

    for (int n : sizes) {
        string kichThuoc = to_string(n);

        // Moi kich thuoc co 5 bo ngau nhien
        for (int lan = 1; lan <= 5; lan++) {
            demRandom += ghiFile(
                "tests/random/random_" + kichThuoc
                + "_" + to_string(lan) + ".txt",
                sinhNgauNhien(n));
        }

        // Moi kich thuoc co 1 bo dong nhat
        demUniform += ghiFile(
            "tests/uniform/uniform_" + kichThuoc + "_1.txt",
            sinhDongNhat(n));

        // Du lieu bat loi chi sinh voi n <= 20
        if (n <= 20) {
            demHard += ghiFile(
                "tests/hard_bnb/hard_bnb_" + kichThuoc + "_1.txt",
                sinhBatLoiNhanhCan(n));
        }

        cout << "Da xu ly kich thuoc n = " << n << endl;
    }

    int demKnown = sinhDuLieuBietDapAn();
    int demInvalid = sinhDuLieuLoi();

    int hopLe = demRandom + demUniform + demHard + demKnown;
    int tong = hopLe + demInvalid;

    cout << "\n========== TONG KET ==========\n";
    cout << "Seed: 42\n";
    cout << "So muc kich thuoc: " << sizes.size() << endl;
    cout << "Du lieu ngau nhien: " << demRandom << endl;
    cout << "Du lieu dong nhat: " << demUniform << endl;
    cout << "Du lieu bat loi: " << demHard << endl;
    cout << "Du lieu biet dap an: " << demKnown << endl;
    cout << "Tong du lieu hop le: " << hopLe << endl;
    cout << "Du lieu khong hop le: " << demInvalid << endl;
    cout << "Tong so file: " << tong << "/140" << endl;
    cout << "Thu muc: " << fs::absolute("tests") << endl;

    return tong == 140 ? 0 : 1;
}
