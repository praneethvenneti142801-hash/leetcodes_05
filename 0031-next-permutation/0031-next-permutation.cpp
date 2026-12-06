class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        int i = static_cast<int>(nums.size()) - 2;

        // Find the first position from the right where nums[i] < nums[i + 1].
        while (i >= 0 && nums[i] >= nums[i + 1]) {
            --i;
        }

        if (i >= 0) {
            // Find the smallest value greater than nums[i] in the suffix.
            int j = static_cast<int>(nums.size()) - 1;
            while (nums[j] <= nums[i]) {
                --j;
            }
            swap(nums[i], nums[j]);
        }

        // Make the suffix as small as possible.
        reverse(nums.begin() + i + 1, nums.end());
    }
};