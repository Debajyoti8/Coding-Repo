class Solution {
public:
    int longestSubarray(vector<int>& nums, int limit) {
        // Approach: Sliding Window + Multiset
        // TC: O(N log N)
        // SC: O(N)

        int n = nums.size();
        int len = 0;

        // Stores current window elements in sorted order
        // Multiset also handles duplicate elements
        multiset<int> st;

        for(int i = 0, j = 0; j < n; j++)
        {
            // Expand window
            st.insert(nums[j]);

            // Maximum absolute difference in current window
            // = maximum element - minimum element

            // Shrink window until it becomes valid
            while(*st.rbegin() - *st.begin() > limit)
            {
                // Remove only one occurrence of nums[i]
                st.erase(st.find(nums[i]));
                i++;
            }

            // Update maximum valid window length
            len = max(len, j-i+1);
        }

        return len;
    }
};