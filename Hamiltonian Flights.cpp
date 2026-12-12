
#include <iostream>
#include <vector>
using namespace std;

const int MAXN = 20;
const int MOD = 1000000007;

int dp[1 << MAXN][MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> adj[MAXN];

    // Nhap danh sach cac canh
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        a--;
        b--;

        adj[b].push_back(a);
    }

    // Trang thai da di qua tat ca thanh pho
    int fullMask = (1 << n) - 1;

    // Khoi tao thanh pho xuat phat
    dp[1][0] = 1;

    for (int mask = 1; mask <= fullMask; mask++) {

        // Bo qua neu khong chua thanh pho xuat phat
        if ((mask & 1) == 0)
            continue;

        // Bo qua neu den dich khi chua di het thanh pho
        if ((mask & (1 << (n - 1))) && mask != fullMask)
            continue;

        for (int u = 1; u < n; u++) {

            // Kiem tra thanh pho u co trong mask khong
            if ((mask & (1 << u)) == 0)
                continue;

            // Loai thanh pho u khoi mask
            int prevMask = mask ^ (1 << u);

            // Duyet cac thanh pho co canh di den u
            for (int v : adj[u]) {

                if (prevMask & (1 << v)) {
                    dp[mask][u] += dp[prevMask][v];

                    if (dp[mask][u] >= MOD)
                        dp[mask][u] -= MOD;
                }
            }
        }
    }

    // Xuat so duong di Hamilton hop le
    cout << dp[fullMask][n - 1] << endl;

    return 0;
}
