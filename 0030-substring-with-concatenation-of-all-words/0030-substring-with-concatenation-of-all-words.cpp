class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> answer;
        if (words.empty()) return answer;

        int wordLen = words[0].size();
        int wordCount = words.size();
        int totalLen = wordLen * wordCount;
        if (s.size() < totalLen) return answer;

        unordered_map<string, int> required;
        for (const string& word : words) {
            ++required[word];
        }

        // Each offset handles one alignment of word-sized chunks.
        for (int offset = 0; offset < wordLen; ++offset) {
            unordered_map<string, int> window;
            int left = offset;
            int matchedWords = 0;

            for (int right = offset; right + wordLen <= s.size(); right += wordLen) {
                string word = s.substr(right, wordLen);

                if (!required.count(word)) {
                    window.clear();
                    matchedWords = 0;
                    left = right + wordLen;
                    continue;
                }

                ++window[word];
                ++matchedWords;

                while (window[word] > required[word]) {
                    string leftWord = s.substr(left, wordLen);
                    --window[leftWord];
                    --matchedWords;
                    left += wordLen;
                }

                if (matchedWords == wordCount) {
                    answer.push_back(left);

                    // Remove one word so overlapping matches can be found.
                    string leftWord = s.substr(left, wordLen);
                    --window[leftWord];
                    --matchedWords;
                    left += wordLen;
                }
            }
        }

        return answer;
    }
};