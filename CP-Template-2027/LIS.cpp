// 1. LIS Length only — O(N log N)
// strict = true  -> Strictly Increasing (<)
// strict = false -> Non-Decreasing (<=)
int lis_length(const vector<int>& a, bool strict = true) {
    vector<int> dp;
    for (int x : a) {
        auto it = strict ? lower_bound(dp.begin(), dp.end(), x)
                         : upper_bound(dp.begin(), dp.end(), x);
        if (it == dp.end()) dp.push_back(x);
        else *it = x;
    }
    return dp.size();
}

// 2. LIS Elements (Reconstruction) — O(N log N)
vector<int> lis_elements(const vector<int>& a, bool strict = true) {
    int n = a.size();
    vector<int> dp, dp_idx, parent(n, -1);

    for (int i = 0; i < n; i++) {
        auto it = strict ? lower_bound(dp.begin(), dp.end(), a[i])
                         : upper_bound(dp.begin(), dp.end(), a[i]);
        int pos = it - dp.begin();

        if (it == dp.end()) {
            dp.push_back(a[i]);
            dp_idx.push_back(i);
        } else {
            *it = a[i];
            dp_idx[pos] = i;
        }
        if (pos > 0) parent[i] = dp_idx[pos - 1];
    }

    vector<int> res;
    for (int cur = dp_idx.back(); cur != -1; cur = parent[cur]) {
        res.push_back(a[cur]);
    }
    reverse(res.begin(), res.end());
    return res;
}
