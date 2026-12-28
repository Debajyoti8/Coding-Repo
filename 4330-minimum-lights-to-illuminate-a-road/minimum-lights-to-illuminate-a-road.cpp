class Solution {
public:
    int minLights(vector<int>& lights) {
        // Approach: Difference Array + Prefix Sum + Greedy
        // TC: O(N + N) = O(N)
        // SC: O(N)

        int n = lights.size();

        // Difference array for range updates
        vector<int> diff(n, 0);

        // STEP 1: Mark illumination ranges of existing bulbs
        for(int i = 0; i < n; i++)
        {
            // Working bulb exists at index i
            if(lights[i] > 0)
            {
                // Calculate left and right illumination boundaries
                int l = max(0, i - lights[i]);
                int r = min(n-1, i + lights[i]);

                // Range update trick: Add +1 to range [l,r]
                diff[l] += 1;

                if(r+1 < n)
                    diff[r+1] -= 1;
            }
        }

        // STEP 2: Calculate prefix sum and greedily place
        // additional bulbs on the fly

        int cnt = 0; // Minimum additional bulbs required
        int sum = 0; // Number of bulbs illuminating current index

        for(int i = 0; i < n; i++)
        {
            // Prefix sum gives current illumination count
            sum += diff[i];

            // Current position is not illuminated
            if(sum == 0)
            {
                // Greedily place bulb at i+1 to maximize
                // coverage towards the right
                // If i is the last index, place it at i itself
                cnt++;

                // New bulb illuminates [i, i+2] within bounds
                // Since diff[i] is already processed,
                // directly increment running prefix sum
                sum++;

                // Calculate rightmost illuminated position
                int r = min(i+2, n-1);

                // Remove effect of additional bulb after r
                if(r+1 < n)
                    diff[r+1] -= 1;
            }
        }

        return cnt;
    }
};