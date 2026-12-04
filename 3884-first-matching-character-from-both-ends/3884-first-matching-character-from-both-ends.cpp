class Solution {
public:
    int firstMatchingIndex(string s) {
       int n=s.size();
       for (int i=0;i<n;i++){
       if (int(s[i]) == int(s[n-i-1]) ) {
        return i;
       }

       } 

       return -1;

    }
};