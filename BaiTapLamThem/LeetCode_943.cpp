#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class Solution {
public:
    string shortestSuperstring(vector<string>& words) {

        int n = static_cast<int>(words.size());
        int FULL = (1 << n) - 1;
        const int INF = 1000000000;

        // 1. Tinh so ky tu trung nhau giua hai chuoi
        vector<vector<int>> overlap(
            n, vector<int>(n, 0)
        );

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {

                if (i == j) continue;

                int len = static_cast<int>(
                    min(words[i].size(), words[j].size())
                    );

                for (int k = len; k > 0; k--) {

                    if (words[i].substr(words[i].size() - k)
                        == words[j].substr(0, k)) {

                        overlap[i][j] = k;
                        break;
                    }
                }
            }
        }

        // 2. Khoi tao bang quy hoach dong
        vector<vector<int>> dp(
            1 << n, vector<int>(n, INF)
        );

        // Luu chuoi truoc do de truy vet
        vector<vector<int>> truoc(
            1 << n, vector<int>(n, -1)
        );

        // Co the bat dau tu bat ky chuoi nao
        for (int i = 0; i < n; i++) {
            dp[1 << i][i] =
                static_cast<int>(words[i].size());
        }

        // 3. Quy hoach dong Bitmask
        for (int mask = 1; mask <= FULL; mask++) {

            for (int i = 0; i < n; i++) {

                if (!(mask & (1 << i))) continue;
                if (dp[mask][i] == INF) continue;

                for (int j = 0; j < n; j++) {

                    // Bo qua chuoi da su dung
                    if (mask & (1 << j)) continue;

                    int newMask = mask | (1 << j);

                    // Do dai sau khi ghep them chuoi j
                    int cost = dp[mask][i]
                        + static_cast<int>(words[j].size())
                        - overlap[i][j];

                    // Cap nhat ket qua tot hon
                    if (cost < dp[newMask][j]) {
                        dp[newMask][j] = cost;
                        truoc[newMask][j] = i;
                    }
                }
            }
        }

        // 4. Tim chuoi ket thuc toi uu
        int cuoi = 0;

        for (int i = 1; i < n; i++) {
            if (dp[FULL][i] < dp[FULL][cuoi])
                cuoi = i;
        }

        // 5. Truy vet thu tu ghep chuoi
        vector<int> thuTu;

        int mask = FULL;
        int current = cuoi;

        while (current != -1) {

            thuTu.push_back(current);

            int previous = truoc[mask][current];

            mask ^= (1 << current);
            current = previous;
        }

        reverse(thuTu.begin(), thuTu.end());

        // 6. Ghép cac chuoi theo thu tu toi uu
        string ketQua = words[thuTu[0]];

        for (int i = 1; i < n; i++) {

            int u = thuTu[i - 1];
            int v = thuTu[i];

            ketQua += words[v].substr(overlap[u][v]);
        }

        return ketQua;
    }
};

int main() {
    Solution s;

    cout << "===== LEETCODE 943 =====\n";

    // test 1
    vector<string> words1 = {
        "alex", "loves", "leetcode"
    };

    string kq1 = s.shortestSuperstring(words1);

    cout << "\nTest 1: " << kq1 << endl;
    cout << "Do dai: " << kq1.size() << endl;

    // test 2
    vector<string> words2 = {
        "catg", "ctaagt", "gcta", "ttca", "atgcatc"
    };

    string kq2 = s.shortestSuperstring(words2);

    cout << "\nTest 2: " << kq2 << endl;
    cout << "Do dai: " << kq2.size() << endl;

    // test 3
    vector<string> words3 = {
        "abc", "bcd", "cde"
    };

    string kq3 = s.shortestSuperstring(words3);

    cout << "\nTest 3: " << kq3 << endl;
    cout << "Do dai: " << kq3.size() << endl;

    // test 4: Chi co mot chuoi
    vector<string> words4 = {
        "hello"
    };

    string kq4 = s.shortestSuperstring(words4);

    cout << "\nTest 4: " << kq4 << endl;
    cout << "Do dai: " << kq4.size() << endl;

    return 0;
}
