class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();

        if (n > m) return false;

        vector<int> left(n + 1), right(n + 1, -1);

        int j = 0;

        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) j++;
            if (j < m) j++;
            left[i + 1] = j;
        }

        right[n] = m;
        j = m - 1;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) j--;
            if (j >= 0) {
                right[i] = j;
                j--;
            }
        }

        for (int i = 0; i < n; i++) {
            if (left[i] < right[i + 1]) return true;
        }

        return false;
    }
};