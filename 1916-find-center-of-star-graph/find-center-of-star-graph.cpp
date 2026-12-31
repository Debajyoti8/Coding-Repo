class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        vector<int> first=edges[0]; //{a,b}
        vector<int> sec=edges[1];   //{c,a}

        if(first[0]==sec[0] || first[0]==sec[1])
            return first[0];
        else 
            return first[1];    
    }
};