/*
------------------------------------------------------------
Problem : LeetCode 981 - Time Based Key-Value Store
Pattern : Hash Map + Binary Search + Time-Ordered Data

Time Complexity :

set():
O(1) Average

- Hash map insertion takes O(1) average time.
- Appending a key-value pair to its vector takes O(1)
  amortized time.

get():
O(log T)

- T = Number of timestamped values stored for the given key.
- Binary search finds the value associated with the
  greatest timestamp less than or equal to the query timestamp.

Space Complexity :
O(N * T)

- N = Number of unique keys.
- T = Average number of timestamped values stored per key.
- Every set operation stores one value-timestamp pair.
- Total storage is proportional to the total number
  of set operations.

Idea:
1. Maintain an unordered_map where:
   - Key = String key.
   - Value = Vector of {value, timestamp} pairs.

2. Implement the set() function:
   - Access the vector associated with the given key.
   - Append the new {value, timestamp} pair.
   - Timestamps are guaranteed to be strictly increasing
     for each key, so the vector remains sorted.

3. Implement the get() function:
   - Search for the requested key in the hash map.
   - If the key does not exist, return an empty string.

4. Retrieve the vector associated with the key.

5. Perform binary search:
   - Initialize low = 0 and high = values.size() - 1.
   - Maintain a result variable initialized to "".

6. Calculate the middle index:
   mid = low + (high - low) / 2

7. Compare the middle timestamp with the requested timestamp:

   Case 1: Exact timestamp match
   - If values[mid].second == timestamp:
       Return values[mid].first immediately.

   Case 2: Middle timestamp is greater
   - If values[mid].second > timestamp:
       Move high = mid - 1.
   - Search the left portion for a valid timestamp.

   Case 3: Middle timestamp is smaller
   - If values[mid].second < timestamp:
       Store values[mid].first in res.
       Move low = mid + 1.
   - Search the right portion for a potentially closer
     valid timestamp.

8. When binary search finishes:
   - Return res.
   - It contains the value associated with the greatest
     timestamp less than or equal to the requested timestamp.
   - If no such timestamp exists, return "".

Key Insight:
The timestamps for each key are strictly increasing,
which means every key's vector is already sorted.

Instead of checking all stored timestamps linearly,
binary search finds the rightmost timestamp that is
less than or equal to the requested timestamp.

The result variable keeps track of the latest valid
value encountered during the search.

Important Concepts:
1. Hash Map:
   Provides efficient access to timestamped values
   associated with a particular key.

2. Vector:
   Stores multiple values and timestamps for each key
   in chronological order.

3. Binary Search:
   Efficiently searches the sorted timestamp sequence.

4. Floor Search:
   The required timestamp is the greatest timestamp
   that is less than or equal to the query timestamp.

5. Exact Match:
   If a timestamp exactly matches the query, its
   corresponding value can be returned immediately.

6. Monotonically Increasing Timestamps:
   The problem guarantees strictly increasing timestamps
   for each key, allowing binary search without sorting.

7. Missing Key / Timestamp:
   Return an empty string when the key does not exist
   or no stored timestamp is less than or equal to
   the requested timestamp.

Complexity Variables:
- N = Number of unique keys.
- T = Number of timestamped values stored for a key.
- S = Total number of set operations.
- set(): O(1) average amortized time.
- get(): O(log T).
- Total Space: O(S), equivalently O(N * T) when T
  represents the average number of entries per key.

------------------------------------------------------------
*/


class TimeMap {
public:
    unordered_map<string, vector<pair<string,int>>> map;
    TimeMap() {}
    
    void set(string key, string value, int timestamp) {
        map[key].push_back({value,timestamp});
    }
    
    string get(string key, int timestamp) {
        auto it = map.find(key);
        if (it == map.end()) {
            return "";
        }
        
        const vector<pair<string, int>>& values = it->second;
        int low = 0;
        int high = (int)values.size() - 1;
        string res = "";
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (values[mid].second == timestamp) {
                return values[mid].first;
            }
            else if (values[mid].second > timestamp) {
                high = mid - 1;
            } else {
                res = values[mid].first;
                low = mid + 1;
            }
        }
        return res;
    }
};
