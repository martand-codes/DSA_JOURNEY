/*
------------------------------------------------------------
Problem : 502. IPO
Pattern : Greedy / Sorting / Max-Heap (Priority Queue)

Time Complexity : O(N log N + K log N)
- Creating the project pairs takes O(N).
- Sorting projects by required capital takes O(N log N).
- Each project is inserted into the max-heap at most once,
  taking O(N log N) overall.
- At most K projects are selected, with each extraction
  taking O(log N).

Space Complexity : O(N)
- Projects vector stores N capital-profit pairs.
- Max-heap can store up to N available projects.

Idea:
1. Create a vector of pairs representing each project:
   {requiredCapital, profit}.

2. Sort all projects in ascending order of required capital.
   - This allows projects to be considered efficiently
     based on the currently available capital.

3. Initialize:
   - i = 0 to track the next unprocessed project.
   - A max-heap to store profits of currently affordable
     projects.
   - w represents the available capital.

4. Repeat at most K times:
   - Insert every project whose required capital is less
     than or equal to the current available capital into
     the max-heap.
   - If the max-heap is empty, no further project can be
     completed, so terminate early.
   - Otherwise, extract the project with the maximum profit.
   - Add its profit to the available capital.

5. Return the final available capital.

Key Insight:
At every step, select the most profitable project among
all projects that can currently be afforded.

Sorting identifies all affordable projects, while the
max-heap efficiently selects the one with the highest
profit.

Completing a project increases available capital, potentially
making additional projects affordable in subsequent rounds.

Important Concepts:
- Greedy Algorithm: Always selects the most profitable
  currently affordable project.
- Sorting: Organizes projects by required capital.
- Max-Heap: Prioritizes projects based on profit.
- Two-Stage Selection:
  1. Determine which projects are affordable.
  2. Select the most profitable affordable project.
- Early Termination: Stops when no affordable project exists.
- Project Selection: Each project is considered only once.

Complexity Variables:
- N = Total number of available projects.
- K = Maximum number of projects that can be completed.
- W = Initial available capital.

------------------------------------------------------------
*/

class Solution {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        int n = profits.size();
        vector<pair<int, int>> projects(n);
        for (int i = 0; i < n; i++) {
            projects[i] = {capital[i], profits[i]};
        }
        sort(projects.begin(), projects.end());
        int i = 0;
        priority_queue<int> maximizeCapital;
        while (k--) {

            while (i < n && projects[i].first <= w) {
                maximizeCapital.push(projects[i].second);
                i++;
            }
            if (maximizeCapital.empty())
                break;
            w += maximizeCapital.top();
            maximizeCapital.pop();
        }
        return w;
    }
};