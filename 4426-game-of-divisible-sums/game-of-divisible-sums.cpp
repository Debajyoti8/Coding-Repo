typedef long long ll;

class Solution {
public:
    long long maxDifference(vector<int>& c) {

        ll n = c.size();

        // State 1: Alice's turn
        vector<ll> dp1a(n+1, 0); // Alice's score
        vector<ll> dp1b(n+1, 0); // Bob's score

        // State 2: Bob's turn
        vector<ll> dp2a(n+1, 0); // Alice's score
        vector<ll> dp2b(n+1, 0); // Bob's score

        // Base case: only one element remains
        dp1a[n-1] = c[n-1];
        dp1b[n-1] = 0;

        dp2a[n-1] = 0;
        dp2b[n-1] = c[n-1];

        // Sum of remaining elements
        ll sum = c[n-1];

        // Bottom-up DP
        // Current state depends on i+1 and i+2
        for(ll i = n-2; i >= 0; i--) {

            sum += c[i];

            // Score collected in the current turn
            ll op1 = c[i];
            ll op2 = 1LL * c[i] + c[i+1];

            ll answer1, answer2;

            // ---------- ALICE'S TURN ----------

            // Option 1: Alice takes one element
            if(op1 % 3 == 0) {
                // Bob plays next
                answer1 = op1 + dp2a[i+1];
            }
            else {
                // Alice plays again
                answer1 = op1 + dp1a[i+1];
            }

            // Option 2: Alice takes two elements
            if(op2 % 3 == 0) {
                // Bob plays next
                answer2 = op2 + dp2a[i+2];
            }
            else {
                // Alice plays again
                answer2 = op2 + dp1a[i+2];
            }

            // Alice maximizes her own score
            dp1a[i] = max(answer1, answer2);

            // Remaining score belongs to Bob
            dp1b[i] = sum - dp1a[i];


            // ---------- BOB'S TURN ----------

            // Option 1: Bob takes one element
            if(op1 % 3 == 0) {
                // Alice plays next
                answer1 = op1 + dp1b[i+1];
            }
            else {
                // Bob plays again
                answer1 = op1 + dp2b[i+1];
            }

            // Option 2: Bob takes two elements
            if(op2 % 3 == 0) {
                // Alice plays next
                answer2 = op2 + dp1b[i+2];
            }
            else {
                // Bob plays again
                answer2 = op2 + dp2b[i+2];
            }

            // Bob maximizes his own score
            dp2b[i] = max(answer1, answer2);

            // Remaining score belongs to Alice
            dp2a[i] = sum - dp2b[i];
        }

        // Initially Alice plays at index 0
        return dp1a[0] - dp1b[0];
    }
};