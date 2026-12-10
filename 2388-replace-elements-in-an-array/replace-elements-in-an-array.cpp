class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        // TC: O(N + M) on average
        // Auxiliary SC: O(N)
        // N = size of nums
        // M = number of operations

        int n = nums.size();

        // Stores element -> index
        unordered_map<int, int> mp;

        // Store the index of each element of nums
        for(int i = 0; i < n; i++) 
            mp[nums[i]] = i;

        // Process operations array
        for(const auto& ops : operations)
        {
            int oldval = ops[0];
            int newval = ops[1];

            // Get index of oldval from map in average O(1)
            int idx = mp[oldval];

            // Replace oldval with newval in nums
            nums[idx] = newval;

            // Remove oldval from map as it no longer exists
            mp.erase(oldval);

            // Store newval with the same index
            // This index may be needed in future operations
            mp[newval] = idx;
        }

        return nums;
    }
};