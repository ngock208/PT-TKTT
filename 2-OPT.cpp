#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
using ll = long long;

ll twoOpt(int n, vector<vector<int>>& d) {
    vector<int> path(n);
    ll bestCost = 0;

    // Khoi tao lo trinh ban dau va tinh luon chi phi ban dau
    for (int i = 0; i < n; i++) {
        path[i] = i;
        bestCost += d[i][(i + 1) % n];
    }

    bool improved = true;
    while (improved) {
        improved = false;
        for (int i = 0; i < n - 1; i++) {
            for (int k = i + 2; k < n; k++) {

                // Bo qua hai canh ke nhau de khong bi lap duong di trong ma tran doi xung
                if (i == 0 && k == n - 1)
                    continue;

                int next = (k + 1) % n;

                // Tinh do chenh lech chi phi khi doi 2 canh
                ll lengthDelta = -(ll)d[path[i]][path[i + 1]] - d[path[k]][path[next]]
                                 + d[path[i]][path[k]] + d[path[i + 1]][path[next]];

                // Neu chieu dai giam di thi moi dao nguoc doan duong
                if (lengthDelta < 0) {
                    reverse(path.begin() + i + 1, path.begin() + k + 1);
                    bestCost += lengthDelta;
                    improved = true;
                }
            }
        }
    }
    return bestCost;
}

int main() {
    int n;
    cin >> n;

    vector<vector<int>> d(n, vector<int>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> d[i][j];
        }
    }

    ll kq = twoOpt(n, d);
    cout << "Duong di ngan nhat: " << kq << "\n";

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
