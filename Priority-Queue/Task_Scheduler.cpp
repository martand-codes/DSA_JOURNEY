/*
------------------------------------------------------------
Problem : 621. Task Scheduler
Pattern : Greedy / Max-Heap (Priority Queue) / Simulation

Time Complexity : O(N)
- Counting task frequencies takes O(N).
- At most 26 distinct task types can exist.
- Each task execution involves heap operations taking
  O(log 26), which is constant.
- Each task is processed once, and at most 26 task types
  are maintained in the heap.

Space Complexity : O(1)
- Frequency array stores 26 task counts.
- Max-heap and temporary vector store at most 26 elements.
- Auxiliary space is constant because the number of
  distinct task types is fixed.

Idea:
1. Create a frequency array of size 26 to count how many
   times each task appears.
2. Insert the non-zero frequencies into a max-heap.
   - The task with the highest remaining frequency is
     prioritized for execution.
3. Process tasks in cycles of length n + 1:
   - Each cycle represents the time required before a task
     can be executed again after its cooldown period.
4. For every cycle:
   - Create a temporary vector to store remaining frequencies.
   - Execute up to n + 1 different tasks.
   - Extract the task with the highest frequency.
   - Decrease its frequency by one.
   - If its frequency is still greater than zero, store it
     in the temporary vector.
   - Increment total time for every executed task.
5. After completing the cycle:
   - Push all remaining frequencies back into the max-heap.
   - If the heap is empty, all tasks are completed, so stop.
   - Otherwise, add the unused cycle slots to total time
     because they represent CPU idle time.
6. Return the total execution time.

Key Insight:
Always execute the tasks with the highest remaining
frequencies first. This helps distribute frequently
occurring tasks across different cycles and prevents
unnecessary idle time.

A cycle has a maximum length of n + 1 because the same
task cannot execute again until n intervals have passed.

Important Concepts:
- Greedy Scheduling: Prioritize tasks with higher frequencies.
- Max-Heap: Retrieves the task with the highest remaining
  frequency.
- Cooldown: A task must wait n intervals before executing
  again.
- Cycle Simulation: Groups execution into intervals of
  length n + 1.
- Idle Time: Remaining cycle slots count as idle intervals
  only when unfinished tasks still exist.
- Early Termination: Avoids counting unnecessary idle time
  after all tasks are completed.

Complexity Variables:
- N = Total number of tasks.
- 26 = Maximum number of distinct uppercase task types.
- n = Cooldown period between identical tasks.

------------------------------------------------------------
*/

class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        priority_queue<int> pq;
        vector<int>mp(26,0);

        for(char i:tasks){
            mp[i-'A']++;  // count the number of times a task needs to be done
        }   
        for(int i=0;i<26;++i){
            if(mp[i]) 
            pq.push(mp[i]);
        }

        int time=0; // stores the total time taken 
        while(!pq.empty()){
            vector<int>remain;
            int cycle=n+1;  // n+1 is the CPU cycle length, if n is the cooldown period then after a task A there will be n more tasks. Hence n+1.

            while(cycle and !pq.empty()){
                int max_freq=pq.top(); // the task at the top should be first assigned the CPU as it has highest frequency
                pq.pop();
                if(max_freq>1){ // task with more than one occurrence, the next occurrence will be done in the next cycle 
                    remain.push_back(max_freq-1); // add it to remaining task list
                }
                ++time; 
                --cycle; 
            }

            for(int count:remain){
                pq.push(count); 
            }
            if(pq.empty())break; // if the priority queue is empty than all tasks are completed and we don't need to include the idle time
            time+=cycle; // this counts the idle time 
        }
        return time;
    }
};