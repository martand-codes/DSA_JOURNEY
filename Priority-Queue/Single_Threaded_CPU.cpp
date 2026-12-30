/*
------------------------------------------------------------
Problem : 1834. Single-Threaded CPU
Pattern : Greedy / Min-Heap (Priority Queue) / Sorting

Time Complexity : O(N log N)
- Appending original indices takes O(N).
- Sorting tasks by enqueue time takes O(N log N).
- Each task is inserted into the min-heap exactly once,
  taking O(N log N) overall.
- Each task is removed from the heap exactly once,
  taking O(N log N) overall.

Space Complexity : O(N)
- The min-heap can store up to N tasks.
- The answer vector stores N task indices.
- Sorting may also require O(N) auxiliary space.

Idea:
1. Append the original index to every task:
   - Each task becomes {enqueueTime, processingTime, index}.
   - The original index is required to construct the answer.

2. Sort all tasks by enqueue time so they can be processed
   in chronological order.

3. Create a min-heap storing:
   {processingTime, originalIndex}

   The heap prioritizes:
   - Tasks with smaller processing times.
   - If processing times are equal, smaller original indices.

4. Initialize:
   - i = 0 to track the next unprocessed sorted task.
   - t = enqueue time of the first task.

5. Simulate CPU execution while tasks remain:
   - Insert every task whose enqueue time is less than
     or equal to the current CPU time into the min-heap.
   - If the heap is empty:
     - No task is currently available.
     - Move CPU time to the next task's enqueue time.
   - Otherwise:
     - Extract the task with the shortest processing time.
     - Add its original index to the answer.
     - Increase CPU time by its processing duration.

6. Continue until every task has been processed.
7. Return the execution order.

Key Insight:
The CPU must always execute the available task with the
shortest processing time. A min-heap efficiently selects
that task, while sorting ensures tasks enter the heap
in enqueue-time order.

If no task is available, the CPU remains idle until the
next task arrives.

Important Concepts:
- Sorting: Organizes tasks by enqueue time.
- Min-Heap: Selects the shortest available task.
- Greedy Scheduling: Always chooses the optimal next task
  according to the problem's priority rules.
- Original Index: Preserves task identity after sorting.
- Idle CPU Time: Advances the current time when no task
  is available.
- Tie-Breaking: Smaller original index is preferred when
  processing times are equal.
- Long Long: Prevents integer overflow when accumulating
  processing times.

Complexity Variables:
- N = Total number of tasks.
- E = Enqueue time of a task.
- P = Processing time of a task.

------------------------------------------------------------
*/

class Solution {
public:
    vector<int> getOrder(vector<vector<int>>& tasks) {
       int n = tasks.size();
        for(int i=0; i<n; i++) tasks[i].push_back(i); 
        sort(tasks.begin(),tasks.end());
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq; 
        vector<int> ans;
        
        int i =0;
        long long t = tasks[0][0]; 
        
        while(!pq.empty() or i<n)
        {
            while(i<n && t>=tasks[i][0]) 
             {
                pq.push({tasks[i][1],tasks[i][2]});
                i++;
             }
           
            if(pq.empty()) 
            {
                t = tasks[i][0];
            }
            
            else  
            {
               pair<int,int> p = pq.top();
               pq.pop();
               ans.push_back(p.second);
               t += p.first; 
            }  
        }
        return ans;
    }
};