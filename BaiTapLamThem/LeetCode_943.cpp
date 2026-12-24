#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class Solution {
public:
    //Tinh so ky tu trung nhau
    int tinhTrung(string a, string b) {
        int k = (int)min(a.size(), b.size());

        for (int i = k; i > 0; i--)
            if (a.substr(a.size() - i) == b.substr(0, i))
                return i;

        return 0;
    }

    string shortestSuperstring(vector<string>& words) {
        int n = (int)words.size();
        int FULL = (1 << n) - 1;
        const int INF = 1e9;

        //Tinh ma tran overlap
        vector<vector<int>> overlap(n, vector<int>(n, 0));

        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (i != j)
                    overlap[i][j] = tinhTrung(words[i], words[j]);

        vector<vector<int>> dp(1 << n, vector<int>(n, INF));
        vector<vector<int>> truoc(1 << n, vector<int>(n, -1));

        for (int i = 0; i < n; i++)
            dp[1 << i][i] = (int)words[i].size();

        //Quy hoach dong Bitmask
        for (int mask = 1; mask <= FULL; mask++) {
            for (int i = 0; i < n; i++) {
                if (dp[mask][i] == INF)
                    continue;

                for (int j = 0; j < n; j++) {
                    if (mask & (1 << j))
                        continue;

                    int newMask = mask | (1 << j);
                    int cost = dp[mask][i] + (int)words[j].size()
                               - overlap[i][j];

                    if (cost < dp[newMask][j]) {
                        dp[newMask][j] = cost;
                        truoc[newMask][j] = i;
                    }
                }
            }
        }

        //Tim chuoi ket thuc toi uu
        int cuoi = 0;

        for (int i = 1; i < n; i++)
            if (dp[FULL][i] < dp[FULL][cuoi])
                cuoi = i;

        //Truy vet
        vector<int> thuTu;
        int mask = FULL;

        while (cuoi != -1) {
            thuTu.push_back(cuoi);
            int previous = truoc[mask][cuoi];
            mask ^= (1 << cuoi);
            cuoi = previous;
        }

        reverse(thuTu.begin(), thuTu.end());

        //Ghep chuoi
        string ketQua = words[thuTu[0]];

        for (int i = 1; i < n; i++)
            ketQua += words[thuTu[i]].substr(
                overlap[thuTu[i - 1]][thuTu[i]]
            );

        return ketQua;
    }
};

int main() {
    Solution s;

    vector<string> words = {"abc", "bcd", "cde"};

    cout << s.shortestSuperstring(words) << endl;

    return 0;
}
