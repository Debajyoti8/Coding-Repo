class Solution {
public:
    int maxLevel(int x, int fastRate, int slowRate, int t) {
//         Time Complexity: O(1)

// The loop can execute at most 100 times because the level increases by exactly 1 in every iteration and cannot exceed 100.

// Therefore, the time complexity is O(1).

// Space Complexity: O(1)

// We only use the given variables and do not create any additional data structures.

// Therefore, the space complexity is O(1).
        int l=x;
        while(t>0 && l<100)
        {
            if(l<70 && t>=fastRate)
            {
                l++;
                t-=fastRate;
            }
            else if(l>=70 && t>=slowRate)
            {
                l++;
                t-=slowRate;
            }
            else 
                break;
        }
        return l;
    }
};