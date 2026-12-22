class Solution {
public:
    int minDeletion(string s, int k) {

        vector<int> freq(26 , 0);
        int result=0;
        for (char c : s){
            freq[c - 'a']++;
        }
        
        sort(freq.begin(),freq.end());
        for(int i=0;i<26-k;i++){
            result += freq[i];
            
        }
        
        return result;
        
    }
};