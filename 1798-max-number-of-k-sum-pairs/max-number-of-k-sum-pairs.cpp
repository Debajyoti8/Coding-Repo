typedef long long ll;

class Solution {
public:
    int maxOperations(vector<int>& nums, int k)
    {
        //we got to know that k can be less than nums[i]
        // TC: O(N) average
        // SC: O(N)

        // Stores element -> frequency of unused elements
        unordered_map<ll,ll> mp;

        ll ans = 0;

        for(auto u : nums)
        {
            ll rhs = (ll)k - u;

            // Check whether an unused complement exists
            if(mp[rhs] > 0)
            {
                // Form a valid pair
                ans++;

                // Consume one occurrence of the complement
                mp[rhs]--;
            }
            else
            {
                // Store current element for future pairs
                mp[u]++;
            }
        }

        return ans;
    }
};