class Solution {
public:
    char nextGreatestLetter(vector<char>& letters, char target) {
        // TC: O(log N)
        // SC: O(1)

        int n=letters.size();
        int l=0,r=n-1;
        int ans=0;      //stores idx 
        while(l<=r)
        {
            int mid=(l+r)>>1;
            if(letters[mid]>target)
            {
                ans=mid;
                r=mid-1;
            }
            else
            l=mid+1;
        }
        return letters[ans];
    }
};