class Solution {
public:

    bool isValid(vector<int> nums, int mid)
    {
        // Create a long long copy to prevent overflow
        // Original array must remain unchanged for future BS calls
        vector<long long> a(nums.begin(), nums.end());

        for(int i = 0; i < a.size()-1; i++)
        {
            // Previous elements' unused capacity has already
            // been considered in the current element

            // If current element still exceeds mid,
            // its excess cannot be accommodated on the left
            if(a[i] > mid)
            {
                return false;
            }

            // Calculate unused capacity of current and
            // previous elements
            long long buffer = mid - a[i];

            // Pass unused capacity to the next element
            // Negative value represents remaining unused capacity
            a[i+1] = a[i+1] - buffer;
        }

        // Check whether the last element can be accommodated
        // after utilizing all previous unused capacity
        return a[a.size()-1] <= mid;
    }

    int minimizeArrayValue(vector<int>& nums) {
        // Pattern: Minimum of Maximum
        // Approach: Binary Search on Answer + Greedy
        // TC: O(N * log(V+2)), V = maximum element
        // SC: O(N) due to array copies

        int n = nums.size();

        // First element can only increase or remain unchanged
        // Hence minimum possible answer is at least nums[0]
        int l = nums[0];

        // Maximum possible answer when no operation is performed
        int r = *max_element(begin(nums), end(nums));

        int ans = r;

        // Find first occurrence of true
        while(l <= r)
        {
            // Assume mid is the maximum allowed element
            int mid = l + (r-l)/2;

            if(isValid(nums, mid))
            {
                // Current maximum is achievable
                // Store answer and try minimizing it further
                ans = mid;
                r = mid-1;
            }
            else
            {
                // Current maximum is too small
                // Increase the allowed maximum
                l = mid+1;
            }
        }

        return ans;
    }
};