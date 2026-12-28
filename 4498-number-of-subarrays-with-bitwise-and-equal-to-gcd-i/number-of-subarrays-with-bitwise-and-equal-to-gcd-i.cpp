#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

class Solution {
public:

    // Represents a compressed interval {l, r, val}
    // All starting indices from l to r have the same
    // AND/GCD value for a fixed ending index i
    struct Node
    {
        ll l;
        ll r;
        ll val;
    };

    // Calculate GCD of two numbers
    ll GCD(ll a, ll b)
    {
        return std::gcd(a, b);
    }

    // Find number of common indices between two intervals
    ll ck(ll l1, ll r1, ll l2, ll r2)
    {
        ll left = max(l1, l2);
        ll right = min(r1, r2);

        // No intersection
        if(left > right)
            return 0;

        // Number of common starting indices
        return right - left + 1;
    }

    long long countSubarrays(vector<int>& a) {

        // Approach: J-trick + Range Compression + Hashing
        // TC: O(N * log²(V+1)) upper bound including GCD
        // SC: O(log(V+1))
        // V = maximum array element (positive integers)

        ll n = a.size();
        ll cost = 0;

        // Stores compressed intervals ending at previous index
        vector<Node> And;
        vector<Node> gcd;

        // Stores updated intervals before compression
        vector<Node> andnew, gcdnew;

        // Stores updated intervals after compression
        vector<Node> andnew2, gcdnew2;

        // AND value -> {left, right}
        unordered_map<ll, pair<ll,ll>> first;

        // GCD value -> {left, right}
        unordered_map<ll, pair<ll,ll>> second;

        // Allocate memory in advance to reduce reallocations
        andnew.reserve(32);
        andnew2.reserve(32);
        gcdnew.reserve(32);
        gcdnew2.reserve(32);

        // J-trick: Fix ending index i
        for(ll i = 0; i < n; i++)
        {
            // Clear temporary vectors for current iteration
            // Do not clear And and gcd because previous
            // intervals are required for extension
            andnew.clear();
            andnew2.clear();
            gcdnew.clear();
            gcdnew2.clear();

            // ==========================================
            // STEP 1: UPDATE AND INTERVALS
            // ==========================================

            // Single-element subarray starting and ending at i
            andnew.push_back({i, i, a[i]});

            // Extend all previous subarrays by including a[i]
            for(auto u : And)
            {
                ll l = u.l;
                ll r = u.r;
                ll value = u.val;

                // New AND after including current element
                ll final_value = value & a[i];

                // Starting index range remains unchanged
                andnew.push_back({l, r, final_value});
            }

            // ==========================================
            // STEP 2: COMPRESS AND INTERVALS
            // ==========================================

            // Initialize with first interval andnew[0]
            ll left = i;
            ll right = i;
            ll vl = a[i];

            // Start from j = 1 because index 0
            // has already been considered
            for(ll j = 1; j < andnew.size(); j++)
            {
                ll cl = andnew[j].l;
                ll cr = andnew[j].r;

                // Same AND value -> merge intervals
                if(andnew[j].val == vl)
                {
                    // Intervals are processed from right to left
                    // Hence only left boundary changes
                    left = cl;
                }
                else
                {
                    // Different AND value
                    // Store previously formed interval
                    andnew2.push_back({left, right, vl});

                    // Start a new interval
                    left = cl;
                    right = cr;
                    vl = andnew[j].val;
                }
            }

            // Store last remaining interval
            andnew2.push_back({left, right, vl});

            // Save compressed AND intervals
            // for current counting and future iteration
            And = andnew2;

            // ==========================================
            // STEP 3: UPDATE GCD INTERVALS
            // ==========================================

            // Single-element subarray
            gcdnew.push_back({i, i, a[i]});

            // Extend all previous subarrays by including a[i]
            for(auto u : gcd)
            {
                ll l = u.l;
                ll r = u.r;
                ll value = u.val;

                // New GCD after including current element
                ll final_value = GCD(value, a[i]);

                gcdnew.push_back({l, r, final_value});
            }

            // ==========================================
            // STEP 4: COMPRESS GCD INTERVALS
            // ==========================================

            // Initialize with first interval gcdnew[0]
            left = i;
            right = i;
            vl = a[i];

            for(ll j = 1; j < gcdnew.size(); j++)
            {
                ll cl = gcdnew[j].l;
                ll cr = gcdnew[j].r;

                // Same GCD value -> merge intervals
                if(gcdnew[j].val == vl)
                {
                    left = cl;
                }
                else
                {
                    // Different GCD value
                    // Store previously formed interval
                    gcdnew2.push_back({left, right, vl});

                    // Start a new interval
                    left = cl;
                    right = cr;
                    vl = gcdnew[j].val;
                }
            }

            // Store last remaining interval
            gcdnew2.push_back({left, right, vl});

            // Save compressed GCD intervals
            gcd = gcdnew2;

            // ==========================================
            // STEP 5: STORE INTERVALS IN HASHMAPS
            // ==========================================

            // Remove intervals of previous ending index
            first.clear();
            second.clear();

            // Store AND value -> range of starting indices
            for(auto u : And)
            {
                ll l = u.l;
                ll r = u.r;
                ll vl = u.val;

                first[vl] = {l, r};
            }

            // Store GCD value -> range of starting indices
            for(auto u : gcd)
            {
                ll l = u.l;
                ll r = u.r;
                ll vl = u.val;

                second[vl] = {l, r};
            }

            // ==========================================
            // STEP 6: FIND INTERSECTION AND COUNT
            // ==========================================

            // Required condition:
            // AND(l...i) == GCD(l...i)

            for(auto itr = first.begin(); itr != first.end(); itr++)
            {
                // Current AND value
                ll z = itr->first;

                // Starting index range having AND = z
                pair<ll,ll> x = itr->second;

                // Check whether same GCD value exists
                if(second.find(z) != second.end())
                {
                    // AND interval
                    ll l1 = x.first;
                    ll r1 = x.second;

                    // GCD interval
                    ll l2 = second[z].first;
                    ll r2 = second[z].second;

                    // Common starting indices satisfy
                    // both AND and GCD conditions

                    cost += ck(l1, r1, l2, r2);
                }
            }
        }

        // Total valid subarrays across all ending indices
        return cost;
    }
};