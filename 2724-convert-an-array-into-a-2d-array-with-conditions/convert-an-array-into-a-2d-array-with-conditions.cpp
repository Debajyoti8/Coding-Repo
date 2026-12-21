class Solution {
public:
    vector<vector<int>> findMatrix(vector<int>& nums) {
        // TC: O(N) average
        // SC: O(N)

        unordered_map<int,int> mp; // Element -> frequency

        vector<vector<int>> ans;

        for(auto x : nums)
        {
            // Previous frequency determines the row index
            int row = mp[x];

            // If required row does not exist, create a new row
            if(row == ans.size())
            {
                ans.push_back({});
            }

            // Insert element into its corresponding row
            ans[row].push_back(x);

            // Increase frequency for future occurrences
            mp[x]++;
        }

        return ans;
    }
};