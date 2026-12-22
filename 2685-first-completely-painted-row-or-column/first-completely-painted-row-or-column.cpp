class Solution {
public:

    int firstCompleteIndex(vector<int>& arr, vector<vector<int>>& mat) {
        // Optimized approach: Hashmap + Min-Max technique
        // TC: O(M*N + M*N + M*N) = O(M*N) average
        // SC: O(M*N)

        int m = mat.size();    // Number of rows
        int n = mat[0].size(); // Number of columns

        // Store element -> index at which it gets painted
        unordered_map<int,int> mp;

        // Precompute painting index of every element
        for(int i=0; i<arr.size(); i++)
        {
            mp[arr[i]] = i;
        }

        // Store earliest completion index among all rows and columns
        int minIdx = INT_MAX;

        // STEP 1: Check completion index of each row
        for(int i=0; i<m; i++)
        {
            int lastIdx = INT_MIN;

            for(int j=0; j<n; j++)
            {
                int val = mat[i][j];

                // Row completes when its last cell gets painted
                lastIdx = max(lastIdx, mp[val]);
            }

            // Minimum completion index among all processed rows
            minIdx = min(minIdx, lastIdx);
        }

        // STEP 2: Check completion index of each column
        for(int j=0; j<n; j++)
        {
            int lastIdx = INT_MIN;

            for(int i=0; i<m; i++)
            {
                int val = mat[i][j];

                // Column completes when its last cell gets painted
                lastIdx = max(lastIdx, mp[val]);
            }

            // Minimum completion index among all rows
            // and processed columns
            minIdx = min(minIdx, lastIdx);
        }

        return minIdx;
    }
};