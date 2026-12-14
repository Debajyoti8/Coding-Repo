/*
Time Complexity: O(M * log(log M) + N^2)
    - Sieve of Eratosthenes: O(M * log(log M))
    - DP (checking all previous elements): O(N^2)
    - Each prime lookup: O(1)

Space Complexity: O(M + N)
    - Prime array: O(M)
    - DP array: O(N)

Where:
    N = size of nums
    M = maximum element in nums
*/

typedef long long ll;

class Solution {
public:

    // Sieve of Eratosthenes to precompute prime numbers
    vector<ll> cntprime(ll b)
    {
        // Initially assume every number is prime
        vector<ll> prime(b, 1);

        // 0 and 1 are not prime numbers
        prime[0] = 0;
        prime[1] = 0;

        for(ll i = 2; i * i < b; i++)
        {
            // Process only prime numbers
            if(prime[i] == 1)
            {
                // Mark all multiples of i as non-prime
                // Start from i*i because smaller multiples
                // have already been marked
                for(ll j = i * i; j < b; j += i)
                {
                    prime[j] = 0;
                }
            }
        }

        return prime;
    }

    int longestGoodSubsequence(vector<int>& nums) {
        ll n = nums.size();

        // Find maximum element to determine sieve size
        ll maxi = *max_element(nums.begin(), nums.end());

        // Precompute primes for O(1) prime checking
        vector<ll> check = cntprime(maxi + 1);

        // dp[i] = longest good subsequence ending at index i
        // Initially, every single element forms a subsequence
        vector<ll> dp(n, 1);

        // Stores the maximum subsequence length
        ll cnt = 1;

        for(int i = 0; i < n; i++)
        {
            // Check all possible previous elements
            for(int j = 0; j < i; j++)
            {
                // Calculate absolute difference
                ll diff = abs(nums[j] - nums[i]);

                // If difference is prime, extend the
                // subsequence ending at index j
                if(check[diff])
                {
                    dp[i] = max(dp[i], 1 + dp[j]);
                }
            }

            // Update the maximum subsequence length
            cnt = max(cnt, dp[i]);
        }

        return cnt;
    }
};