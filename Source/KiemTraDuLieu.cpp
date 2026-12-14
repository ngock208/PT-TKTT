
#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <map>
#include "TSP.h"

using namespace std;
namespace fs = filesystem;

// Thong tin cua bo test
struct ThongTinTest {
    int n;
    bool hopLe;
};

// Thong ke theo loai du lieu
struct ThongKe {
    int pass = 0;
    int fail = 0;
};

// 1. Tao danh sach cac file can kiem tra
map<string, ThongTinTest> taoDanhSach() {
    map<string, ThongTinTest> ds;

    vector<int> sizes = {
        5, 6, 7, 8, 9, 10, 11, 12,
        14, 16, 18, 20,
        50, 100, 200, 300, 500, 700, 1000
    };

    for (int n : sizes) {
        string s = to_string(n);

        // Du lieu ngau nhien
        for (int lan = 1; lan <= 5; lan++) {
            ds["random/random_" + s + "_"
                + to_string(lan) + ".txt"] = { n, true };
        }

        // Du lieu dong nhat
        ds["uniform/uniform_" + s + "_1.txt"] = { n, true };

        // Du lieu bat loi
        if (n <= 20)
            ds["hard_bnb/hard_bnb_" + s + "_1.txt"] = { n, true };
    }

    // Du lieu co dap an biet truoc
    for (int n = 2; n <= 5; n++) {
        ds["known/known_" + to_string(n)
            + "_01.txt"] = { n, true };
    }

    // Du lieu khong hop le
    for (int i = 1; i <= 10; i++) {
        string stt = to_string(i);
        if (i < 10) stt = "0" + stt;

        ds["invalid/loi_" + stt + ".txt"] = { 0, false };
    }

    return ds;
}

// 2. Kiem tra mot file
bool kiemTraFile(const string& tenFile, ThongTinTest test) {
    if (!fs::is_regular_file(tenFile)) {
        cout << "[FAIL] Thieu file: " << tenFile << endl;
        return false;
    }

    int n;
    vector<vector<int>> d;
    string loi;

    bool hopLe = docMaTran(tenFile, n, d, loi);

    // File hop le phai doc duoc va dung kich thuoc
    // File loi phai bi tu choi
    bool pass = (hopLe == test.hopLe);

    if (hopLe && n != test.n) {
        pass = false;
        loi = "Sai kich thuoc ma tran.";
    }

    if (!pass && loi.empty())
        loi = "Khong phat hien duoc du lieu loi.";

    if (pass)
        cout << "[PASS] ";
    else
        cout << "[FAIL] ";

    cout << tenFile;

    if (!loi.empty())
        cout << " - " << loi;

    cout << endl;
    return pass;
}

// 3. Ham main
int main() {
    if (!fs::is_directory("tests")) {
        cout << "Khong tim thay thu muc tests.\n";
        cout << "Hay chay SinhDuLieu.cpp truoc.\n";
        return 1;
    }

    auto danhSach = taoDanhSach();
    map<string, ThongKe> thongKe;

    int tongPass = 0, tongFail = 0;
    int soFile = 0;

    // Kiem tra cac file du kien
    for (const auto& item : danhSach) {
        string tenFile = "tests/" + item.first;
        string loai = item.first.substr(0, item.first.find('/'));

        if (kiemTraFile(tenFile, item.second)) {
            thongKe[loai].pass++;
            tongPass++;
        }
        else {
            thongKe[loai].fail++;
            tongFail++;
        }
    }

    // Dem file thuc te va phat hien file thua
    for (const auto& entry : fs::recursive_directory_iterator("tests")) {
        if (!entry.is_regular_file() ||
            entry.path().extension() != ".txt")
            continue;

        soFile++;

        string tenFile =
            fs::relative(entry.path(), "tests").generic_string();

        if (danhSach.count(tenFile) == 0) {
            cout << "[FAIL] File thua: " << tenFile << endl;

            string loai = tenFile.substr(0, tenFile.find('/'));
            thongKe[loai].fail++;
            tongFail++;
        }
    }

    // Kiem tra truong hop file khong ton tai
    int n;
    vector<vector<int>> d;
    string loi;
    string fileLoi = "tests/invalid/khongTonTai.txt";

    cout << "\n===== KIEM TRA BO SUNG =====\n";

    if (!fs::exists(fileLoi) &&
        !docMaTran(fileLoi, n, d, loi)) {
        cout << "[PASS] Kiem tra file khong ton tai\n";
        tongPass++;
    }
    else {
        cout << "[FAIL] Kiem tra file khong ton tai\n";
        tongFail++;
    }

    // Thong ke ket qua theo loai
    cout << "\n===== THONG KE THEO LOAI =====\n";

    for (const auto& item : thongKe) {
        cout << item.first
            << " | PASS: " << item.second.pass
            << " | FAIL: " << item.second.fail << endl;
    }

    cout << "\n===== TONG KET =====\n";
    cout << "So file du kien: " << danhSach.size() << endl;
    cout << "So file da gap: " << soFile << endl;
    cout << "PASS: " << tongPass << endl;
    cout << "FAIL: " << tongFail << endl;

    if (tongFail == 0 && soFile == danhSach.size()) {
        cout << "\nTat ca du lieu deu dat yeu cau!\n";
        return 0;
    }

    cout << "\nDu lieu chua dat yeu cau!\n";
    return 1;
}
