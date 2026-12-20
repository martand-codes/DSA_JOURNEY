/*
------------------------------------------------------------
Problem : 630. Course Schedule III
Pattern : Greedy Algorithm + Sorting
          + Max Heap (Priority Queue)

Time Complexity :
O(N log N)

- N = Number of courses.

1. Sorting courses by deadline:
   O(N log N)

2. Iterating through all courses:
   - Each course is processed once.
   - Heap insertion and deletion take O(log N).
   - Each course causes at most one heap insertion and
     one heap deletion.

Overall: O(N log N)

Space Complexity :
O(N)

- The max heap can store at most N course durations.
- Sorting is performed in-place, excluding implementation-
  dependent sorting stack space.

Idea:
1. Sort all courses in ascending order of their deadlines.
   - Courses with earlier deadlines are considered first.
   - This helps ensure that the selected courses satisfy
     their deadlines in chronological order.

2. Initialize:
   - sum = Total duration of currently selected courses.
   - Max heap = Stores the durations of selected courses.
   - The largest duration is always available at the top.

3. Iterate through the sorted courses:
   - Extract the current course's duration and deadline.

4. Case 1: Current course can be completed within its deadline.

   If:
   sum + duration <= deadline

   Then:
   - Add its duration to sum.
   - Insert its duration into the max heap.

5. Case 2: Current course cannot be completed within
   its deadline.

   If:
   sum + duration > deadline

   Check whether the heap contains a course whose duration
   is greater than the current course's duration.

   If:
   pq.top() > duration

   Then:
   - Remove the previously selected course with the
     maximum duration.
   - Subtract its duration from sum.
   - Add the current course's duration to sum.
   - Insert the current course's duration into the heap.

6. If the current course cannot fit and is not shorter
   than the longest selected course, skip it.

7. After processing all courses, return pq.size().
   - The heap contains the maximum number of courses
     selected by the greedy strategy.

Key Insight:
- Sorting by deadline ensures that courses are considered
  in the order of their deadlines.
- When the total duration exceeds the current deadline,
  removing the longest selected course frees the maximum
  possible amount of time.
- Replacing a longer course with a shorter one preserves
  the number of selected courses while making the schedule
  more flexible for future courses.
- The max heap allows us to efficiently identify and
  remove the longest selected course.

Important Concepts:
- Greedy Strategy: Always prioritize courses with earlier
  deadlines.
- Sorting: Processes courses in increasing deadline order.
- Max Heap: Maintains the longest selected course at the top.
- Replacement Optimization: Replaces a longer selected
  course with a shorter current course when beneficial.
- The heap size represents the number of courses selected.

Correctness Insight:
- For a fixed number of selected courses, minimizing their
  total duration leaves the maximum available time for
  future courses.
- The replacement step maintains this property without
  reducing the number of selected courses.

Complexity Variables:
- N = Total number of courses.
- duration = Time required to complete a course.
- deadline = Latest time by which a course must finish.

------------------------------------------------------------
*/

class Solution {
public:
    static bool comp(vector<int>&a, vector<int>&b) {
		return a[1] < b[1];
	}
    
	int scheduleCourse(vector<vector<int>>& courses) {
		int n = courses.size();
		sort(courses.begin(), courses.end(), comp);
		priority_queue<int>pq;
		int sum = 0;
		for(auto it : courses) {
			int duration  = it[0];
			int deadline = it[1];
			if(sum + duration <= deadline) {
				sum += duration;
				pq.push(duration);
			}
			else if(pq.size() && pq.top() > duration){ 
				sum += duration - pq.top();
				pq.pop();
				pq.push(duration);
			}
		}
		return pq.size();
	}
};