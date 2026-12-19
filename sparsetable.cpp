#include <bits/stdc++.h>
using namespace std;

class SparseTable {
    vector<vector<int>> st;
    vector<int> lg;

    int merge(int a, int b) {
        return min(a, b);
    }

public:
    SparseTable(const vector<int>& a) {
        int n = a.size();

        lg.resize(n + 1);
        for (int i = 2; i <= n; i++)
            lg[i] = lg[i / 2] + 1;

        int K = lg[n] + 1;

        st.assign(K, vector<int>(n));
        st[0] = a;

        for (int j = 1; j < K; j++) {
            for (int i = 0; i + (1LL << j) <= n; i++) {
                st[j][i] = merge(
                    st[j - 1][i],
                    st[j - 1][i + (1LL << (j - 1))]
                );
            }
        }
    }

    // Inclusive, 0-indexed
    int query(int l, int r) {
        int k = lg[r - l + 1];

        return merge(
            st[k][l],
            st[k][r - (1LL << k) + 1]
        );
    }
};


class SparseTable {
    vector<vector<int>> st;
    vector<int> lg;

    int merge(int a, int b) {
        return a + b;
    }

    int identity = 0;

public:
    SparseTable(const vector<int>& a) {
        int n = a.size();

        lg.resize(n + 1);
        for (int i = 2; i <= n; i++)
            lg[i] = lg[i / 2] + 1;

        int K = lg[n] + 1;

        st.assign(K, vector<int>(n));
        st[0] = a;

        for (int j = 1; j < K; j++) {
            for (int i = 0; i + (1LL << j) <= n; i++) {
                st[j][i] = merge(
                    st[j - 1][i],
                    st[j - 1][i + (1LL << (j - 1))]
                );
            }
        }
    }

    // Inclusive, 0-indexed
    int query(int l, int r) {
        int ans = identity;

        while (l <= r) {
            int k = lg[r - l + 1];
            ans = merge(ans, st[k][l]);
            l += (1LL << k);
        }

        return ans;
    }
};
