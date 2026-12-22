class Solution {
public:
    int minDeletion(string s, int k) {
        // TC: O(N + 26 log 26) = O(N)
        // SC: O(26) = O(1)

        vector<int> freq(26,0);

        // Count frequency of each character
        for(auto c:s)
            freq[c-'a']++;

        // Store frequencies of only distinct present characters
        vector<int> f;

        for(int x:freq)
        {
            if(x>0)
                f.push_back(x);
        }

        // Greedy: Remove characters with minimum frequency first
        sort(f.begin(),f.end());

        // Number of distinct characters to completely remove
        int remove = max(0, (int)f.size()-k);

        int ans = 0;

        // Add minimum frequencies to minimize total deletions
        for(int i=0; i<remove; i++)
            ans += f[i];

        return ans;
    }
};