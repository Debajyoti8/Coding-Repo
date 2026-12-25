class Solution {
public:
    char nextGreatestLetter(vector<char>& letters, char target) {
        // TC: O(log N)
        // SC: O(1)

        // Find the first character strictly greater than target
        auto it = upper_bound(letters.begin(), letters.end(), target);

        // If no greater character exists, wrap around
        // and return the first character
        return it == letters.end() ? letters[0] : *it;
    }
};