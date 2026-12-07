class Solution {
public:
    int minimumBuckets(string hamsters) {
        // TC: O(N)
        // SC: O(1) auxiliary space

        int n = hamsters.size();
        int cnt = 0;

        for(int i = 0; i < n; i++)
        {
            // Ignore empty positions and existing buckets
            if(hamsters[i] != 'H')
                continue;

            // CASE 1: Hamster is already fed by a bucket
            // placed on its left side
            if(i > 0 && hamsters[i-1] == 'B')
                continue;

            // CASE 2: Prioritize placing a bucket on the right
            // because it may also feed the next hamster
            if(i < n-1 && hamsters[i+1] == '.')
            {
                hamsters[i+1] = 'B';
                cnt++;
            }

            // CASE 3: If the right side is unavailable,
            // try placing a bucket on the left
            else if(i > 0 && hamsters[i-1] == '.')
            {
                hamsters[i-1] = 'B';
                cnt++;
            }

            // CASE 4: Neither side is available
            // It is impossible to feed this hamster
            else
                return -1;
        }

        // Minimum number of buckets required
        return cnt;
    }
};