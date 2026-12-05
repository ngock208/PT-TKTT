// Thuat toan cai thien loi giai bang cach dao nguoc mot doan duong di.
// Uu diem: co the cai thien chat luong loi giai ban dau.
// Nhuoc diem: khong dam bao tim duoc loi giai toi uu.
// Moi luot quet: O(n^2).
// Tong thoi gian: phu thuoc vao so luot cai thien.
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include "TSP.h"

using namespace std;

KetQua twoOpt(int n, const vector<vector<int>>& d) {
    vector<int> path(n);
    ll bestCost = 0;

    // Khoi tao lo trinh ban dau
    for (int i = 0; i < n; i++) {
        path[i] = i;
        bestCost += d[i][(i + 1) % n];
    }

    bool improved = true;

    while (improved) {
        improved = false;

        for (int i = 0; i < n - 1; i++) {
            for (int k = i + 2; k < n; k++) {

                if (i == 0 && k == n - 1)
                    continue;

                int next = (k + 1) % n;

                ll lengthDelta =
                    -(ll)d[path[i]][path[i + 1]]
                    - d[path[k]][path[next]]
                    + d[path[i]][path[k]]
                    + d[path[i + 1]][path[next]];

                if (lengthDelta < 0) {
                    reverse(
                        path.begin() + i + 1,
                        path.begin() + k + 1
                    );

                    bestCost += lengthDelta;
                    improved = true;
                }
            }
        }
    }

    // Them thanh pho xuat phat vao cuoi hanh trinh
    path.push_back(0);

    return { bestCost, path };
}
int main() {
    vector<int> kichThuoc = {
        5, 6, 8, 10, 12, 14, 16, 18, 20,
        50, 100, 200, 300, 500, 700, 1000
    };

    int tongFile = 0;
    int docThanhCong = 0;
    int docThatBai = 0;
    int daChay = 0;

    cout << "========== KIEM THU 2-OPT =========="
        << endl;

    for (int nDuKien : kichThuoc) {
        for (int lan = 1; lan <= 5; lan++) {

            tongFile++;

            string tenFile = "testTSP/tsp_"
                + to_string(nDuKien) + "_"
                + to_string(lan) + ".txt";

            int n;
            vector<vector<int>> d;
            string loi;

            if (!docMaTran(tenFile, n, d, loi)) {
                cout << "Doc that bai: " << tenFile << endl;
                cout << "Ly do: " << loi << endl;
                docThatBai++;
                continue;
            }

            if (n != nDuKien) {
                cout << "Kich thuoc khong khop: "
                    << tenFile << endl;
                docThatBai++;
                continue;
            }

            docThanhCong++;

            KetQua ketQua = twoOpt(n, d);

            daChay++;

            cout << "\nFile: " << tenFile << endl;
            cout << "So thanh pho: " << n << endl;
            cout << "Chi phi tim duoc: " << ketQua.chiPhi << endl;

            if (n <= 20) {
                cout << "Duong di: ";

                for (int i = 0; i < (int)ketQua.duongDi.size(); i++) {
                    cout << ketQua.duongDi[i];

                    if (i < (int)ketQua.duongDi.size() - 1) {
                        cout << " -> ";
                    }
                }

                cout << endl;
            }
        }
    }

    cout << "\n========== TONG KET ==========" << endl;
    cout << "Tong so file: " << tongFile << endl;
    cout << "Doc thanh cong: " << docThanhCong << endl;
    cout << "Doc that bai: " << docThatBai << endl;
    cout << "Da chay 2-Opt: " << daChay << endl;

    return 0;
}

//MA GIA
//TWO_OPT(n, d)
//    path := [0, 1, ..., n - 1]
//    bestCost := 0
//    for i := 0 to n - 1 do
//        bestCost := bestCost + d[i][(i + 1) mod n]
//    end for
//
//    improved := true
//    while improved do
//        improved := false
//        for i := 0 to n - 2 do
//            for k := i + 2 to n - 1 do
//                if i = 0 and k = n - 1 then
//                    continue
//                end if
//
//                next_k := (k + 1) mod n
//                lengthDelta := -d[path[i]][path[i + 1]] - d[path[k]][path[next_k]]
//                               + d[path[i]][path[k]] + d[path[i + 1]][path[next_k]]
//
//                if lengthDelta < 0 then
//                    reverse(path[i + 1 ... k])
//                    bestCost := bestCost + lengthDelta
//                    improved := true
//                end if
//            end for
//        end for
//    end while
//
//    return bestCost
//end function
