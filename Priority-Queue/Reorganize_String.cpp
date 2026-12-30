/*
------------------------------------------------------------
Problem : 767. Reorganize String
Pattern : Greedy / Max-Heap (Priority Queue) / Frequency Counting

Time Complexity : O(N + K log K)
- Building the frequency map takes O(N).
- Inserting K distinct characters into the max-heap takes
  O(K log K).
- Each character is processed once, with heap operations
  taking O(log K).
- Total heap processing takes O(N log K).

Space Complexity : O(K + N)
- Frequency map stores at most K distinct characters.
- Max-heap stores at most K character-frequency pairs.
- Result string requires O(N) space.
- Since the character set is fixed (26 lowercase letters),
  auxiliary space excluding the result is O(1).

Idea:
1. Build a frequency map to count the occurrences of
   every character in the input string.

2. Create a max-heap containing:
   {character, frequency}
   - Characters with higher frequencies are prioritized.

3. Initialize:
   - An empty result string.
   - A previous character-frequency pair with frequency 0.

4. While the max-heap is not empty:
   - Extract the character with the highest remaining frequency.
   - Append that character to the result.
   - If the previously used character still has remaining
     occurrences, push it back into the max-heap.
   - Decrease the current character's frequency by one.
   - Store the current character as the previous character.

5. The previously used character is temporarily kept outside
   the heap so that it cannot be selected in consecutive
   iterations.

6. After processing:
   - If the result length is smaller than the input length,
     a valid rearrangement is impossible.
   - Return an empty string in that case.
   - Otherwise, return the reorganized string.

Key Insight:
Always select the currently most frequent character, but
temporarily prevent the previously selected character from
being selected again.

By delaying the previous character's reinsertion until after
another character is selected, consecutive identical
characters are avoided.

Important Concepts:
- Frequency Counting: Tracks occurrences of each character.
- Max-Heap: Prioritizes characters with higher remaining
  frequencies.
- Greedy Approach: Uses the most frequent available character
  to reduce the chance of leaving too many occurrences
  for the remaining positions.
- Previous Element Tracking: Prevents adjacent identical
  characters.
- Feasibility Check: If all characters cannot be placed,
  the result length will be smaller than the input length.
- Custom Comparator: Orders heap elements by frequency.

Complexity Variables:
- N = Length of the input string.
- K = Number of distinct characters in the string.

------------------------------------------------------------
*/

class Solution {
public:
    string reorganizeString(string s) {
        unordered_map<char, int> charFreq;
        for (char c : s) {
            charFreq[c]++;
        }

        auto comp = [](const pair<char, int>& a, const pair<char, int>& b) {
            return a.second < b.second;
        };

        priority_queue<pair<char, int>, vector<pair<char, int>>, decltype(comp)> maxHeap(comp);
        for (const auto& entry : charFreq) {
            maxHeap.push({entry.first, entry.second});
        }

        string res = "";
        pair<char, int> prev = {'#', 0};

        while (!maxHeap.empty()) {
            pair<char, int> current = maxHeap.top();
            maxHeap.pop();
            res += current.first;

            if (prev.second > 0) {
                maxHeap.push(prev);
            }

            current.second--;
            prev = current;
        }

        if (res.size() != s.size()) {
            return "";
        }

        return res;        
    }
};