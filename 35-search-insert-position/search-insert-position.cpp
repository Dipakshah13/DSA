class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        // int n = nums.size();

        // // Better Way
        // // Using a Variable to  c to handle mid count
        // int start = 0;
        // int end= n-1;

        // while(start <= end)
        // {
        //     // interger overflow
        //     int mid = start + (end-start)/2 ;

        //     if(nums[mid] == target)
        //     {
        //         return mid;
        //     }
        //     else if(nums[mid] < target)
        //     {
        //         start = mid+1;
        //     }
        //     else
        //     {
        //         int c = mid;
        //         end = mid-1;
        //         return c;
        //     }

        // }
        // return c;

        // Optimized way
        // THE start pointer will handle it
        int n = nums.size();

        int start = 0;
        int end = n - 1;

        while (start <= end) {
            // interger overflow
            int mid = start + (end - start) / 2;

            if (nums[mid] == target) {
                return mid;
            } else if (nums[mid] < target) {
                start = mid + 1;
            } else {

                end = mid - 1;
            }
        }
        return start;
    }
};