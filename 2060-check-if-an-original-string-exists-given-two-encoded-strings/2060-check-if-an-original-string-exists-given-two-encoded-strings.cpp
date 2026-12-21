class Solution {
public:
    unordered_map<string, bool> memo;

    bool dfs(string& s1, string& s2, int i, int j, int diff) {
        string key = to_string(i) + "," + to_string(j) + "," + to_string(diff);

        if (memo.count(key)) return memo[key];

        if (i == s1.size() && j == s2.size())
            return diff == 0;

        int num = 0;

        for (int k = i; k < min((int)s1.size(), i + 3); k++) {
            if (!isdigit(s1[k])) break;

            num = num * 10 + (s1[k] - '0');

            if (dfs(s1, s2, k + 1, j, diff + num))
                return memo[key] = true;
        }

        num = 0;

        for (int k = j; k < min((int)s2.size(), j + 3); k++) {
            if (!isdigit(s2[k])) break;

            num = num * 10 + (s2[k] - '0');

            if (dfs(s1, s2, i, k + 1, diff - num))
                return memo[key] = true;
        }

        if (diff > 0 && j < s2.size() && !isdigit(s2[j])) {
            if (dfs(s1, s2, i, j + 1, diff - 1))
                return memo[key] = true;
        }

        if (diff < 0 && i < s1.size() && !isdigit(s1[i])) {
            if (dfs(s1, s2, i + 1, j, diff + 1))
                return memo[key] = true;
        }

        if (diff == 0 && i < s1.size() && j < s2.size() &&
            islower(s1[i]) && islower(s2[j]) && s1[i] == s2[j]) {
            if (dfs(s1, s2, i + 1, j + 1, 0))
                return memo[key] = true;
        }

        return memo[key] = false;
    }

    bool possiblyEquals(string s1, string s2) {
        memo.clear();
        return dfs(s1, s2, 0, 0, 0);
    }
};
