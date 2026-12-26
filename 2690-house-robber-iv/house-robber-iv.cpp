class Solution {
public:

    // Check whether we can rob at least k non-adjacent
    // houses with maximum allowed capability mid
    // TC: O(N)
    bool isPossible(vector<int>& nums, int mid, int k)
    {
        int house = 0;

        for(int i=0; i<nums.size(); i++)
        {
            // Greedy: Rob the earliest eligible house
            // to leave maximum space for future selections
            if(nums[i] <= mid)
            {
                house++;

                // Skip adjacent house
                // Together with loop increment, i moves by 2
                i++;

                // No need to check remaining houses
                if(house >= k)
                    return true;
            }
        }

        return false;
    }

    int minCapability(vector<int>& nums, int k) {
        // TC: O(N * log(V+1))
        // SC: O(1)
        // V = maxElement - minElement + 1

        // Pattern -> Minimum of maximum
        // Binary search on ans (capability here)
        // Find first valid capability

        int l = *min_element(nums.begin(), nums.end());
        int r = *max_element(nums.begin(), nums.end());

        int ans = r;

        while(l <= r)
        {
            int mid = l + (r-l)/2;

            if(isPossible(nums, mid, k))
            {
                // Current capability is sufficient
                ans = mid;

                // Try to minimize capability further
                r = mid-1;
            }
            else
            {
                // Cannot rob k non-adjacent houses
                // Increase capability
                l = mid+1;
            }
        }

        return ans;
    }
};