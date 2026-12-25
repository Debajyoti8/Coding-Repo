class Solution {
public:
    char nextGreatestLetter(vector<char>& letters, char target) {
        // TC O(n) 
        // SC O(1)
        vector<int> f(26,0);
        int n=letters.size();
        for(int i=0;i<n;i++)    //O(n)
        f[letters[i]-'a']++;

        for(int i=(target-'a')+1;i<26;i++) //O(n)
        {
            if(f[i]>=1)
            return i + 'a';
        }
        return letters[0];
    }
};