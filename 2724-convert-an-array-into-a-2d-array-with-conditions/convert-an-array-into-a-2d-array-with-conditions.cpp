class Solution {
public:
    vector<vector<int>> findMatrix(vector<int>& nums) {
        // TC: O(N^2) worst case
        // Auxiliary SC: O(1) excluding output
        // SC including output: O(N)

        // Initially create one empty row
        vector<vector<int>> ans(1);

        int n = nums.size();

        // Traverse each element of original array
        for(int i = 0; i < n; i++)
        {
            // Check whether current element has been inserted
            int ins = 0;

            // Traverse all existing rows
            for(int j = 0; j < ans.size(); j++)
            {
                // Check whether nums[i] exists in current row
                int ch = 0;

                // Traverse elements of current row
                for(int k = 0; k < ans[j].size(); k++)
                {
                    if(ans[j][k] == nums[i])
                    {
                        ch = 1;
                    }
                }

                // If element is absent, insert into current row
                if(ch == 0)
                {
                    ans[j].push_back(nums[i]);

                    // Mark current element as inserted
                    ins = 1;

                    // No need to check further rows
                    break;
                }
            }

            // Element already exists in every existing row
            // Therefore create a new row
            if(ins == 0)
            {
                ans.push_back({nums[i]});
            }
        }

        return ans;
    }
};