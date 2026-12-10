class Solution {
public:
    int firstUniqChar(string s) {
        //Optimised method of single traversal
        // TC: O(N)
        // SC: O(1) - at most 26 distinct characters

        int n = s.size();

        // Points to the first possible unique character
        int idx = 0;

        // Stores character -> frequency
        unordered_map<char, int> freq;

        for(int i = 0; i < n; i++)
        {
            // Update frequency of current character
            freq[s[i]]++;

            // Skip repeating characters permanently
            // Check boundary before accessing s[idx]
            while(idx < n && freq[s[idx]] > 1)
            {
                idx++;
            }

            // All characters are repeating
            // No unique character is possible
            if(idx == n) return -1;
        }

        // Index of first non-repeating character
        return idx;
    }
};