/*
------------------------------------------------------------
Problem : 1405. Longest Happy String
Pattern : Greedy / Max-Heap (Priority Queue) / Frequency Counting

Time Complexity : O(N log 3) = O(N)
- N = a + b + c, the total number of available characters.
- Each iteration appends one character to the result.
- Heap operations take O(log 3) because at most three
  distinct characters are stored.
- Each character can be appended at most once per iteration.

Space Complexity : O(1)
- The priority queue stores at most three character-frequency
  pairs.
- Auxiliary space is constant.
- The result string requires O(N) space.

Idea:
1. Create a max-heap storing:
   {frequency, character}
   - Insert only characters with positive frequencies.
   - The character with the highest remaining frequency
     is always prioritized.

2. Initialize an empty result string.

3. While the max-heap is not empty:
   - Extract the character with the highest frequency.
   - Check whether appending it would create three
     consecutive identical characters.

4. If appending the character is valid:
   - Append it to the result.
   - Decrease its frequency by one.
   - If its frequency is still positive, push it back
     into the max-heap.

5. If appending the character would create three
   consecutive identical characters:
   - Check whether another character is available.
   - If the heap is empty, no valid character can be added,
     so terminate the process.
   - Otherwise, extract the second most frequent character.
   - Append that character instead.
   - Decrease its frequency and reinsert it if necessary.
   - Push the previously extracted most frequent character
     back into the heap without decreasing its frequency.

6. Continue until no more valid characters can be appended.
7. Return the resulting longest happy string.

Key Insight:
Always prioritize the character with the highest remaining
frequency, but never allow three consecutive identical
characters.

When the most frequent character cannot be used because
of the consecutive-character restriction, temporarily use
the second most frequent character to break the repetition.

Important Concepts:
- Max-Heap: Prioritizes characters with the highest
  remaining frequencies.
- Greedy Approach: Uses the most frequent available
  character whenever it is valid.
- Frequency Management: Decreases a character's count
  only when it is actually appended.
- Consecutive Character Restriction: No character can
  appear more than twice consecutively.
- Alternative Selection: Uses the second most frequent
  character when the most frequent one is temporarily
  invalid.
- Early Termination: Stops when no valid character
  can be appended.

Complexity Variables:
- N = a + b + c, total number of available characters.
- At most 3 distinct characters are maintained in the heap.

------------------------------------------------------------
*/


class Solution {
public:
    string longestDiverseString(int a, int b, int c) {
        // Priority queue to store the characters and their counts.
        priority_queue<pair<int, char>> pq;
        if (a > 0) pq.push({a, 'a'});
        if (b > 0) pq.push({b, 'b'});
        if (c > 0) pq.push({c, 'c'});

        string result = "";

        while (!pq.empty()) {
            // Get the character with the most count.
            auto [count1, char1] = pq.top();
            pq.pop();

            // Check if the last two characters in result are the same.
            if (result.size() >= 2 && result.back() == char1 && result[result.size() - 2] == char1) {
                if (pq.empty()) break;  // No valid characters left.

                // Get the second most character.
                auto [count2, char2] = pq.top();
                pq.pop();

                // Add the second character to avoid consecutive repetition.
                result += char2;
                count2--;

                if (count2 > 0) pq.push({count2, char2});

                // Push back the most frequent character for later use.
                pq.push({count1, char1});
            } else {
                // If no repetition issue, add the most frequent character.
                result += char1;
                count1--;

                if (count1 > 0) pq.push({count1, char1});
            }
        }

        return result;
    }
};