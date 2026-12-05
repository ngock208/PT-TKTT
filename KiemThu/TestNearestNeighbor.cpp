//chua them file kiem thu
//Khong toi uu. Nhuoc điem: van cho ra ket qua sai. Uu điem: de cai dat
//Do phuc tap: O(n^2)

// Thuat toan xap xi, khong dam bao tim duoc loi giai toi uu.
// Uu diem: de cai dat, thoi gian chay nhanh.
// Nhuoc diem: chat luong loi giai phu thuoc vao du lieu.
// Do phuc tap: O(n^2).
#include <iostream>
#include <vector>
#include <climits>
#include <string>
#include "TSP.h"

using namespace std;
using ll = long long;

KetQua nearestNeighbor(
    int n,
    const vector<vector<int>>& d
) {
    vector<bool> visited(n, false);
    vector<int> path;

    int current = 0;
    visited[0] = true;

    ll tong = 0;
    path.push_back(0);

    for (int i = 1; i < n; i++) {
        ll minCost = LLONG_MAX;
        int next = -1;

        for (int j = 1; j < n; j++) {
            if (!visited[j] && d[current][j] < minCost) {
                minCost = d[current][j];
                next = j;
            }
        }

        tong += minCost;
        current = next;
        visited[current] = true;

        path.push_back(current);
    }

    // Quay ve thanh pho 0
    tong += d[current][0];
    path.push_back(0);

    return { tong, path };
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

    cout << "========== KIEM THU NEAREST NEIGHBOR =========="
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

            KetQua ketQua = nearestNeighbor(n, d);

            daChay++;

            cout << "\nFile: " << tenFile << endl;
            cout << "So thanh pho: " << n << endl;
            cout << "Chi phi tim duoc: " << ketQua.chiPhi << endl;

            // Chi in hanh trinh voi kich thuoc nho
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
    cout << "Da chay Nearest Neighbor: " << daChay << endl;

    return 0;
}

//MÃ GIẢ
//THUẬT TOÁN NEAREST_NEIGHBOR(n, d)
//    Khởi tạo mảng visited[n] = false
//    current = 0
//    visited[0] = true
//    tong = 0
//    FOR i = 1 TO n - 1 DO
//        minCost = VÔ CÙNG
//        next = -1
//        FOR j = 1 TO n - 1 DO
//            IF visited[j] = false AND d[current][j] < minCost THEN
//                minCost = d[current][j]
//                next = j
//            END IF
//        END FOR
//        tong = tong + minCost
//        current = next
//        visited[current] = true
//    END FOR
//    Quay về thành phố xuất phát
//    tong = tong + d[current][0]
//    RETURN tong
