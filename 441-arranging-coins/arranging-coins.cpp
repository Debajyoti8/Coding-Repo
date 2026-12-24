class Solution {
public:
    int arrangeCoins(int n) {
        // TC: O(1)
        // SC: O(1)

        // Gauss sum formula:
        // k*(k+1)/2 <= n
        // k^2 + k - 2n <= 0

        // Using quadratic formula
        // 8LL prevents integer overflow
        return floor((sqrt(1 + 8LL*n) - 1) / 2);
    }
};