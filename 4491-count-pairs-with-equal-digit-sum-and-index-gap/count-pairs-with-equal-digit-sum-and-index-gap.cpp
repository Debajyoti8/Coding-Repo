typedef long long ll;
class Solution {
public:

    ll digsum(ll v)
    {
        ll sum=0;
        while(v!=0)
        {
            sum+=v%10;
            v/=10;
        }
        return sum;
    }
    
    long long countPairs(vector<int>& nums, int d) {
        ll n=nums.size();
        if(n==1) return 0;
        
        unordered_map<ll,ll> mp; //digsum ,freq
        ll ans=0;
        for(int j=d;j<n;j++)
        {
            ll i=j-d; //when i gets valid add it to hashmap first then check valid pair with j
            if(i>=0) 
            mp[digsum(nums[i])]++;

            if(mp.find(digsum(nums[j]))!=mp.end())
            ans+=mp[digsum(nums[j])];
            i++;
        }

        return ans;
    }
};