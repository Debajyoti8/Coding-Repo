class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        // TC: O(N) on average
        // SC: O(N)

        int n = nums.size();
        if(n == 0 || n == 1) return n;

        // present: checks whether an element exists in nums
        // xplor: checks whether an element has been explored
        unordered_map<int, bool> present, xplor;

        int maxi = 1;

        // Mark all existing elements as present
        for(auto x : nums)
            present[x] = 1;

        for(auto x : nums)
        {
            // Explore only if:
            // 1. x has not been explored previously
            // 2. x-1 does not exist, so x is the
            //    starting element of a consecutive sequence
            if(!xplor[x] && !present[x-1])
            {
                int cnt = 0;
                int st = x;

                // Explore all consecutive elements
                // starting from x
                while(present[st])
                {
                    cnt++;

                    // Mark current element as explored
                    // to avoid repeated exploration
                    xplor[st] = 1;

                    // Move to the next consecutive element
                    st++;
                }

                // Update maximum consecutive sequence length
                maxi = max(maxi, cnt);
            }
        }

        return maxi;
    }
};