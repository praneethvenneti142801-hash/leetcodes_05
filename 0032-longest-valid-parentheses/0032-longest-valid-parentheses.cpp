class Solution {
public:
    int longestValidParentheses(string s) {
        stack<int> indices;
        indices.push(-1);
        int longest = 0;

        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            if (s[i] == '(') {
                indices.push(i);
            } else {
                indices.pop();

                if (indices.empty()) {
                    indices.push(i);
                } else {
                    longest = max(longest, i - indices.top());
                }
            }
        }

        return longest;
    }
};