class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        int n = nums.size();

        int maxfreq=1;
        
        unordered_map<int,int> mp;

        int i=0;
        for(i = 0; i < n;i++)
        {
            mp[nums[i]]++;
        }

        for(auto i : mp)
        {
            // int key = i.first;
            int value = i.second;

            if(value > maxfreq)
            {
                return true;
            }
            
        }
        return false;
        
    }
};