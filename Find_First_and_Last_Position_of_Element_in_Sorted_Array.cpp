class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        auto findBound = [&](bool isFirst) -> int {
            int low = 0, high = static_cast<int>(nums.size()) - 1;
            int bound = -1;
            while (low <= high) {
                int mid = low + (high - low) / 2;
                if (nums[mid] == target) {
                    bound = mid;
                    if (isFirst) {
                        high = mid - 1;
                    } else {
                        low = mid + 1;
                    }
                } else if (nums[mid] < target) {
                    low = mid + 1;
                } else {
                    high = mid - 1;
                }
            }
            return bound;
        };

        int first = findBound(true);
        if (first == -1) {
            return {-1, -1};
        }
        int last = findBound(false);
        return {first, last};
    }
};
