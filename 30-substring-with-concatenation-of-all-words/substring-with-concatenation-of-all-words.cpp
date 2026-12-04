class Solution {
    public:
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> result;
        if (s.empty() || words.empty()) return result;

        int n = s.size();
        int num_words = words.size();
        int word_len = words[0].size();
        int total_len = num_words * word_len;

        if (n < total_len) return result;

        unordered_map<string, int> word_freq;
        for (const string& w : words) {
            word_freq[w]++;
        }

        // Slide a window of word_len chunks for each possible alignment offset
        for (int offset = 0; offset < word_len; ++offset) {
            int left = offset;
            int count = 0;
            unordered_map<string, int> seen;

            for (int j = offset; j <= n - word_len; j += word_len) {
                string curr = s.substr(j, word_len);

                if (word_freq.count(curr)) {
                    seen[curr]++;
                    count++;

                    // Shrink from the left if curr appears more times than allowed
                    while (seen[curr] > word_freq[curr]) {
                        string left_word = s.substr(left, word_len);
                        seen[left_word]--;
                        count--;
                        left += word_len;
                    }

                    // All words matched
                    if (count == num_words) {
                        result.push_back(left);
                        string left_word = s.substr(left, word_len);
                        seen[left_word]--;
                        count--;
                        left += word_len;
                    }
                } else {
                    // Invalid word breaks the chain; reset window
                    seen.clear();
                    count = 0;
                    left = j + word_len;
                }
            }
        }

        return result;
    }
};                            
    