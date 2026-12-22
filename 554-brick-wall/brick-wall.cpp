class Solution {
public:
    int leastBricks(vector<vector<int>>& wall) 
    {
        // TC: O(N) average, N = total number of bricks
        // SC: O(N) worst case

        // Store internal edge position -> frequency
        unordered_map<long long,long long> mp;

        long long maxi = 0;

        for(int i=0; i<wall.size(); i++)
        {
            // Reset prefix sum for every new row
            long long sum = 0;

            // Exclude last brick to avoid rightmost boundary
            for(int j=0; j<wall[i].size()-1; j++)
            {
                // Prefix sum gives current brick's edge position
                sum += (long long)wall[i][j];

                // Count rows having an edge at this position
                mp[sum]++;

                // Maximum number of rows where a brick
                // can be avoided by drawing a vertical line
                maxi = max(maxi, mp[sum]);
            }
        }

        // Minimum bricks crossed =
        // Total rows - Maximum common edge frequency
        return wall.size() - maxi;
    }
};