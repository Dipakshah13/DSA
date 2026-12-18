class Solution {
public:
    int majorityElement(vector<int>& nums) {
        
        int n = nums.size();
        unordered_map<int,int> maj;
        for(int i =0; i < n;i++)
        {
                maj[nums[i]]++;
        }

        for(auto i : maj)
        {
            int key = i.first;
            int value = i.second;
            if(value > n/2)
            {
                return key;
            }
        }
        return -1;
       

    }
};