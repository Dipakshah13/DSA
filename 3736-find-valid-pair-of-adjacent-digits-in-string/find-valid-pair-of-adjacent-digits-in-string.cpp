class Solution {
public:
    string findValidPair(string s) {
        
        int n = s.size();

        unordered_map<char,int> mp;
        for(int i=0; i < n;i++)
        {
            mp[s[i]]++;
        }

        for(int i =0; i< n-1;i++)
        {
            if(s[i] != s[i+1] &&  mp[s[i]] == s[i] - '0' &&
                mp[s[i+1]] == s[i+1] - '0')
            {
                 return {s[i],s[i+1]};
            }
           
        }
        return {};
    }
};