class Solution {
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());

        vector<vector<int>> result;
        vector<int> current;

        function<void(int, int)> backtrack = [&](int start, int remaining) {
            if (remaining == 0) {
                result.push_back(current);
                return;
            }

            for (int i = start; i < candidates.size(); ++i) {
                if (i > start && candidates[i] == candidates[i - 1]) {
                    continue; // Skip duplicate choices at this level
                }
                if (candidates[i] > remaining) {
                    break; // Sorted, so later values are too large
                }

                current.push_back(candidates[i]);
                backtrack(i + 1, remaining - candidates[i]); // Each index used once
                current.pop_back();
            }
        };

        backtrack(0, target);
        return result;
    }
};