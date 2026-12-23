class Solution {
public:
    int search(vector<int>& a, int target) {
        // TC: O(log N + log N) = O(log N)
        // SC: O(1)

        int n = a.size();
        int low = 0, high = n-1;

        // STEP 1: Find valley (index of minimum element)
        while(low < high)
        {
            int mid = low + (high-low)/2;

            if(a[mid] > a[high])
            {
                // Minimum element lies on the right
                low = mid+1;
            }
            else
            {
                // Minimum lies on the left or at mid itself
                high = mid;
            }
        }

        int valley = low;

        // STEP 2: Identify the sorted range
        // in which target can be present
        int l, r;

        if(target >= a[valley] && target <= a[n-1])
        {
            l = valley;
            r = n-1;
        }
        else
        {
            l = 0;
            r = valley-1;
        }

        // STEP 3: Normal binary search
        while(l <= r)
        {
            int mid = l + (r-l)/2;

            if(a[mid] == target)
                return mid;

            else if(a[mid] > target)
                r = mid-1;

            else
                l = mid+1;
        }

        return -1;
    }
};