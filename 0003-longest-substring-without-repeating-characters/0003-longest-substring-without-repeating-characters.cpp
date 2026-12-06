class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        vector<int> lastSeen(256, -1);
        int left = 0;
        int best = 0;

        for (int right = 0; right < s.size(); ++right) {
            unsigned char c = s[right];
            left = max(left, lastSeen[c] + 1);
            lastSeen[c] = right;
            best = max(best, right - left + 1);
        }

        return best;
    }
};