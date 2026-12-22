class Solution {
public:

    int firstCompleteIndex(vector<int>& arr, vector<vector<int>>& mat) {
        // Optimized approach: Hashmap + Frequency arrays
        // TC: O(M*N + M*N) = O(M*N) average
        // SC: O(M*N + M + N) = O(M*N)

        int m = mat.size();    // Number of rows
        int n = mat[0].size(); // Number of columns

        // Store matrix value -> {row, col}
        unordered_map<int, pair<int,int>> mp;

        // rowcnt[i] = number of painted cells in row i
        vector<int> rowcnt(m,0);

        // colcnt[j] = number of painted cells in column j
        vector<int> colcnt(n,0);

        // Precompute position of every matrix element
        // TC: O(M*N) average
        for(int i=0; i<m; i++)
        {
            for(int j=0; j<n; j++)
            {
                mp[mat[i][j]] = {i,j};
            }
        }

        // Process elements in the given painting order
        // TC: O(M*N) average
        for(int i=0; i<m*n; i++)
        {
            int val = arr[i];

            // Find position of current element using hashmap
            auto [row,col] = mp[val];

            // Painting a cell increases the painted count
            // of its corresponding row and column
            rowcnt[row]++;
            colcnt[col]++;

            // Every row contains n elements
            // Every column contains m elements
            // Check completion in O(1) time
            if(rowcnt[row]==n || colcnt[col]==m)
                return i; // Earliest valid index
        }

        return -1;
    }
};