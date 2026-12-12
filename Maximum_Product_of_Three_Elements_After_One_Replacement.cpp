class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long max1 = -1e18, max2 = -1e18;
        long long min1 = 1e18, min2 = 1e18;

        for (int x : nums) {
            long long val = x;
            if (val >= max1) {
                max2 = max1;
                max1 = val;
            } else if (val > max2) {
                max2 = val;
            }

            if (val <= min1) {
                min2 = min1;
                min1 = val;
            } else if (val < min2) {
                min2 = val;
            }
        }

        long long bestPairProduct = max({max1 * max2, min1 * min2, max1 * min1});
        if (bestPairProduct <= 0) {
            return 0;
        }
        return bestPairProduct * 100000LL;
    }
};
