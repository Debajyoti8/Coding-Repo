class Solution {
public:
    long long findPermutationDifference(string s, string t) {
        // Approach: Sorting + Greedy
        // TC: O(N log N)
        // SC: O(N)

        int n = s.size();

        // Store {character, original index}
        vector<pair<char,int>> arr1, arr2;

        for(int i = 0; i < n; i++)
        {
            arr1.push_back({s[i], i});
            arr2.push_back({t[i], i});
        }

        // Sort primarily by character
        // For same characters, sort by original index
        sort(begin(arr1), end(arr1));
        sort(begin(arr2), end(arr2));

        long long ans = 0;

        // Since both strings are anagrams,
        // corresponding characters will be equal after sorting

        // Greedily match first occurrence with first occurrence,
        // second occurrence with second occurrence and so on
        for(int i = 0; i < n; i++)
        {
            ans += abs(arr1[i].second - arr2[i].second);
        }

        return ans;
    }
};