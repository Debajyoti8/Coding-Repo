class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        // TC: O(N * L) average
        // SC: O(N * L)
        // L = maximum length of a string

        unordered_map<string, int> mp;

        // Store frequency of each string
        for(auto &s : arr)
        {
            mp[s]++;
        }

        int c = 0;

        // Traverse original array to maintain input order
        for(auto &s : arr)
        {
            // Distinct string occurs exactly once
            if(mp[s] == 1)
            {
                c++;

                // Found kth distinct string
                if(c == k)
                    return s;
            }
        }

        // Fewer than k distinct strings exist
        return "";
    }
};