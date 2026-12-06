class Solution {
public:
    string longestPalindrome(string s) {
        int start = 0, bestLength = 1;

        auto expand = [&](int left, int right) {
            while (left >= 0 && right < s.size() && s[left] == s[right]) {
                --left;
                ++right;
            }

            int length = right - left - 1;
            if (length > bestLength) {
                bestLength = length;
                start = left + 1;
            }
        };

        for (int i = 0; i < s.size(); ++i) {
            expand(i, i);       // Odd-length palindrome
            expand(i, i + 1);   // Even-length palindrome
        }

        return s.substr(start, bestLength);
    }
};