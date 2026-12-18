class Solution {
public:
    bool canConstruct(string ransomNote, string magazine) {
        
        unordered_map<char,int> mag;

        for(int i : magazine)
        {
            mag[i]++;
        }

        for(auto i : ransomNote)
        {
            if(mag[i] <= 0)
            {
                return false;
            }
            else
            {
                mag[i]--;
            }
        }
        return true;
    }
};