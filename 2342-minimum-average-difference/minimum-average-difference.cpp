class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        // TC: O(N)
        // SC: O(N)

        int n = nums.size();

        if(n == 1) return 0;

        // p[i] = sum of elements from index 0 to i
        // s[i] = sum of elements from index i+1 to n-1

        vector<long long> p(n), s(n, 0);

        // Calculate prefix sums
        p[0] = nums[0];

        for(int i = 1; i < n; i++)
        {
            p[i] = p[i-1] + nums[i];
        }

        // Calculate suffix sums (excluding current index)
        s[n-1] = 0;

        for(int i = n-2; i >= 0; i--)
        {
            s[i] = s[i+1] + nums[i+1];
        }

        long long mini = LLONG_MAX;
        int ans = 0;

        // Blue Stick Method
        for(int i = 0; i < n; i++)
        {
            // Left portion contains i+1 elements
            long long leftAvg = p[i] / (i+1);

            // Right portion contains n-i-1 elements
            long long rightAvg = 0;

            // Avoid division by zero at the last index
            if(i != n-1)
                rightAvg = s[i] / (n-i-1);

            // Calculate absolute average difference
            long long diff = abs(leftAvg - rightAvg);

            // Strictly smaller to preserve the smallest index
            // in case of equal average differences
            if(diff < mini)
            {
                mini = diff;
                ans = i;
            }
        }

        // Return index, not minimum average difference
        return ans;
    }
};