//Chua them file kiem thu
//Do phuc tap: tất cả trường hợp đều là O(n!)
#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <string>
#include "TSP.h"

using namespace std;


KetQua vetCan(int n, const vector<vector<int>>& d) {
    vector<int> path;

    for (int i = 1; i < n; i++) {
        path.push_back(i);
    }

    KetQua kq;
    kq.chiPhi = LLONG_MAX;

    do {
        ll tong = 0;
        int current = 0;

        vector<int> duongDi;
        duongDi.push_back(0);

        for (int i = 0; i < (int)path.size(); i++) {
            tong += d[current][path[i]];
            current = path[i];
            duongDi.push_back(current);
        }

        tong += d[current][0];
        duongDi.push_back(0);

        if (tong < kq.chiPhi) {
            kq.chiPhi = tong;
            kq.duongDi = duongDi;
        }

    } while (next_permutation(path.begin(), path.end()));

    return kq;
}



int main() {

    vector<int> kichThuoc = {
        5, 6, 8, 10, 12, 14, 16, 18,
        20, 50, 100, 200, 300, 500, 700, 1000
    };

    int tongFile = 0;
    int docThanhCong = 0;
    int docThatBai = 0;
    int daChay = 0;
    int boQua = 0;

    for (int nDuKien : kichThuoc) {

        for (int lan = 1; lan <= 5; lan++) {

            tongFile++;

            string tenFile = "testTSP/tsp_" +
                to_string(nDuKien) + "_" +
                to_string(lan) + ".txt";

            int n;
            vector<vector<int>> d;
            string loi;

            if (!docMaTran(tenFile, n, d, loi)) {
                cout << "Doc that bai: " << loi << endl;
                docThatBai++;
                continue;
            }

            if (n != nDuKien) {
                cout << "Sai kich thuoc ma tran: "
                    << tenFile << endl;
                docThatBai++;
                continue;
            }

            docThanhCong++;

            // Chi chay Vet can voi n <= 10
            if (n > 10) {
                cout << "Da doc: " << tenFile
                    << " | Bo qua Vet can vi n qua lon"
                    << endl;
                boQua++;
                continue;
            }

            KetQua kq = vetCan(n, d);
            daChay++;

            cout << "File: " << tenFile << endl;
            cout << "So thanh pho: " << n << endl;
            cout << "Chi phi toi uu: " << kq.chiPhi << endl;

            cout << "Duong di: ";
            for (int i = 0; i < (int)kq.duongDi.size(); i++) {
                cout << kq.duongDi[i];

                if (i < (int)kq.duongDi.size() - 1) {
                    cout << " -> ";
                }
            }

            cout << endl;
            cout << "-----------------------------" << endl;
        }
    }

    cout << "\n========== TONG KET ==========" << endl;
    cout << "Tong so file: " << tongFile << endl;
    cout << "Doc thanh cong: " << docThanhCong << endl;
    cout << "Doc that bai: " << docThatBai << endl;
    cout << "Da chay Vet can: " << daChay << endl;
    cout << "Bo qua do n qua lon: " << boQua << endl;

    return 0;
}


// MA GIA
// VET_CAN(n, d)
//     path := [1, 2, ..., n−1]
//     MIN := LLONG_MAX
//     do {
//         tong := 0
//         current := 0
//         for i := 0 to n−2 do
//             tong := tong + d[current][path[i]]
//             current := path[i]
//         end for
//         tong := tong + d[current][0]
//         if tong < MIN then
//             MIN := tong
//     while(next_permutation(path.begin(), path.end())
//     return (MIN)
// end function
