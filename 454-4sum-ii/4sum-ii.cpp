typedef long long ll;

class Solution {
public:
    int fourSumCount(vector<int>& nums1, vector<int>& nums2,
                     vector<int>& nums3, vector<int>& nums4)
    {
        // TC: O(N^2) average
        // SC: O(N^2)

        int n = nums1.size();

        // Stores (nums3[k] + nums4[l]) -> frequency
        unordered_map<ll,ll> mp;

        // Precompute all possible pair sums of nums3 and nums4
        for(int k = 0; k < n; k++)
        {
            for(int l = 0; l < n; l++)
            {
                mp[nums3[k] + nums4[l]]++;
            }
        }

        ll cnt = 0;

        // Traverse all possible pairs of nums1 and nums2
        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < n; j++)
            {
                ll sum = nums1[i] + nums2[j];

                // Required condition:
                // nums3[k] + nums4[l] = -(nums1[i] + nums2[j])

                if(mp.find(-sum) != mp.end())
                {
                    // Add frequency of all valid (k,l) pairs
                    cnt += mp[-sum];
                }
            }
        }

        return cnt;
    }
};