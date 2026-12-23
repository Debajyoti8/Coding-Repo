class Solution {
public:
    int search(vector<int>& a, int target) {
        // TC: O(log N + log N) = O(log N)
        // SC: O(1)

        int n = a.size();

        int l1 = -1, l2 = -1;
        int r1 = -1, r2 = -1;
        int valley = -1;
        int low = 0, high = n-1;

        // Base cases
        if(n == 1)
        {
            if(a[0] == target)
                return 0;

            return -1;
        }

        if(n == 2)
        {
            if(a[0] == target)
                return 0;
            else if(a[1] == target)
                return 1;
            else
                return -1;
        }

        // STEP 1: Calculate valley

        // Already sorted array
        if(a[low] <= a[high])
        {
            l1 = low;
            r1 = high;
        }
        else
        {
            while(low <= high)
            {
                int mid = low + (high-low)/2;

                // Current element is valley
                if(mid-1 >= 0 && a[mid-1] > a[mid])
                {
                    valley = mid;
                    break;
                }

                // Next element is valley
                else if(mid+1 < n && a[mid] > a[mid+1])
                {
                    valley = mid+1;
                    break;
                }

                // Mid belongs to right sorted portion
                // Search for valley towards left
                else if(a[mid] <= a[n-1])
                {
                    high = mid-1;
                }

                // Mid belongs to left sorted portion
                // Search for valley towards right
                else
                {
                    low = mid+1;
                }
            }

            // Divide rotated array into two sorted ranges
            l1 = 0;
            r1 = valley-1;

            l2 = valley;
            r2 = n-1;
        }

        // STEP 2: Identify target range
        int l = -1, r = -1;

        // Check first sorted range
        if(l1 != -1 && r1 != -1)
        {
            if(a[l1] <= target && target <= a[r1])
            {
                l = l1;
                r = r1;
            }
        }

        // Check second sorted range
        if(l2 != -1 && r2 != -1)
        {
            if(a[l2] <= target && target <= a[r2])
            {
                l = l2;
                r = r2;
            }
        }

        // Target does not lie in either range
        if(l == -1)
            return -1;

        // STEP 3: Normal binary search on selected range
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