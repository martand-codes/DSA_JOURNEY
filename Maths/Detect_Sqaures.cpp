/*
------------------------------------------------------------
Problem : 2013. Detect Squares
Pattern : Hash Map / Frequency Counting / Geometry

Time Complexity :

add():
O(log P), where P is the number of distinct points stored
in the map.

count():
O(P * log P), where P is the number of distinct points.
The algorithm iterates over all stored points and performs
map lookups for the remaining square corners.

Space Complexity :
O(P), where P is the number of distinct points stored.

Idea:
1. Use an ordered map to maintain the frequency of every
   point coordinate:
   mp[{x, y}] = frequency of the point.

2. add(point):
   - Extract the x and y coordinates.
   - Increment the frequency of the corresponding point.
   - Duplicate points are counted separately.

3. count(point):
   - Treat the given point (qx, qy) as one corner of the
     potential square.
   - Initialize the result count to 0.
   - Iterate over every distinct point stored in the map.

4. For each stored point (x, y):
   - Check whether it can serve as the diagonally opposite
     corner of an axis-aligned square.
   - The horizontal and vertical distances must be equal:
     abs(qx - x) == abs(qy - y).
   - Skip points where x == qx or y == qy because they
     cannot form a square with non-zero side length.

5. Identify the other two corners:
   - (x, qy)
   - (qx, y)

6. Check whether both remaining corners exist in the map.

7. Calculate the number of possible squares using:
   frequency(x, y) *
   frequency(x, qy) *
   frequency(qx, y)

8. Add this product to the result and return the total
   number of squares.

Key Insight:
For an axis-aligned square, the two diagonally opposite
corners must have equal absolute horizontal and vertical
distances.

Once the query point and its diagonally opposite point
are known, the other two corners are uniquely determined.

Multiplying the frequencies of the three stored corners
counts every possible combination of duplicate points.

Important Concepts:
1. Frequency Counting:
   Multiple occurrences of the same coordinate are stored
   using a frequency rather than separate entries.

2. Diagonal Identification:
   A point (x, y) forms a valid diagonal with (qx, qy)
   when:
   abs(qx - x) == abs(qy - y).

3. Axis-Aligned Square:
   The condition x != qx and y != qy ensures that the
   square has a non-zero side length.

4. Duplicate Handling:
   The frequency product accounts for every possible
   combination of the three stored points.

5. Ordered Map:
   map provides O(log P) insertion and lookup operations.

Complexity Variables:
- P: Number of distinct points stored in the map.
- add(): O(log P).
- count(): O(P log P).
- Space: O(P).

Important Implementation Note:
The query point itself is treated as one corner of the
square and is not multiplied into the frequency product.

The three frequencies correspond only to the other
three corners. This correctly handles duplicate points
and repeated additions.

------------------------------------------------------------
*/

class DetectSquares {
public:

    map<pair<int,int>,int> mp;
    DetectSquares() {
        
    }
    
    void add(vector<int> point) {
        mp[{point[0],point[1]}]++;
    }
    
    int count(vector<int> point) {
        int res=0;
        int qx = point[0];
        int qy = point[1];
        for(auto it:mp){
            int x = it.first.first;
            int y = it.first.second;
            if (abs(qy - y) != abs(qx - x) || x == qx || y == qy) continue;
            if(mp[{x,qy}] && mp[{qx,y}]){
                res += mp[{x,qy}]*mp[{qx,y}]*mp[{x,y}];
            }
            
        }

        return res;
    }
};

/**
 * Your DetectSquares object will be instantiated and called as such:
 * DetectSquares* obj = new DetectSquares();
 * obj->add(point);
 * int param_2 = obj->count(point);
 */