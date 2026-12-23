class Solution {
public:
    int findMin(vector<int>& nums) {
        // TC: O(log N)
        // SC: O(1)

        int n = nums.size();
        int low = 0, high = n-1;

        // Minimum element always lies within [low, high]
        // Stop when only one candidate remains
        while(low < high)
        {
            // Prevent integer overflow
            int mid = low + (high-low)/2;

            if(nums[mid] <= nums[high])
            {
                // Right portion [mid, high] is sorted
                // Minimum lies towards left or at mid itself
                high = mid; // Mid can be minimum
            }
            else
            {
                // A drop exists after mid
                // Minimum lies strictly towards right
                low = mid+1; // Mid cannot be minimum
            }
        }

        // low == high gives the index of minimum element
        return nums[low];
    }
};