class Solution {
public:
    vector<string> commonChars(vector<string>& words) {
        // TC: O(N * L) on average
        // SC: O(1) auxiliary space for frequency maps
        // N = number of words, L = maximum length of a word
        // O(L) extra space for word copy and output array

        // Stores minimum frequency of each character
        // across all the words
        unordered_map<char, int> freq;

        // Initialize with a large value so that
        // minimum frequency can be calculated later
        for(auto ch = 'a'; ch <= 'z'; ch++)
            freq[ch] = 1000;

        // Traverse every word
        for(auto word : words)
        {
            // Stores character frequency of the current word
            unordered_map<char, int> freqch;

            // Count frequency of each character in current word
            for(auto ch : word)
            {
                freqch[ch]++;
            }

            // Update minimum frequency of every character
            // across all the words processed so far
            for(auto ch = 'a'; ch <= 'z'; ch++)
                freq[ch] = min(freq[ch], freqch[ch]);

            // If a character is absent in any word,
            // its minimum frequency becomes 0 permanently
        }

        // Stores all common characters, including duplicates
        vector<string> ans;

        for(auto ch = 'a'; ch <= 'z'; ch++)
        {
            // Insert character according to its minimum frequency
            while(freq[ch] > 0)
            {
                // Convert a single character into a string
                ans.push_back(string(1, ch));

                freq[ch]--;
            }
        }

        return ans;
    }
};