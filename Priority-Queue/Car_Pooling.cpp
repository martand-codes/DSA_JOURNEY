/*
------------------------------------------------------------
Problem : 1094. Car Pooling
Pattern : Array / Simulation / Prefix Sum Concept

Time Complexity : O(M * D)
- Finding the maximum destination takes O(M).
- Iterate through every location from 0 to D.
- For each location, iterate through all M trips to check
  pickup and drop-off conditions.
- Total simulation takes O(M * D).

Space Complexity : O(1)
- Only a constant number of variables are used.
- No additional data structure is created.

Idea:
1. Find the maximum destination among all trips.
   - This determines the maximum location that needs
     to be simulated.

2. Initialize the current passenger count to 0.

3. Iterate through every location from 0 to the maximum
   destination:
   - Check every trip to determine whether passengers
     need to be picked up or dropped off.

4. Pickup Condition:
   - If the current location matches the trip's starting
     location, add the number of passengers to the count.

5. Drop-off Condition:
   - If the current location matches the trip's destination,
     subtract the number of passengers from the count.

6. After processing all trips at the current location:
   - Check whether the current passenger count exceeds
     the vehicle's capacity.
   - If it does, return false immediately.

7. If every location is processed without exceeding
   capacity, return true.

Key Insight:
The number of passengers changes only at pickup and
drop-off locations.

At each location, process both pickups and drop-offs
before checking capacity.

Drop-offs are processed before pickups in the logical
trip interpretation because passengers leaving at a
location free seats for passengers boarding there.
However, this implementation checks capacity only after
both operations, so the final passenger count is correct.

Important Concepts:
- Simulation: Tracks passenger count across locations.
- Pickup and Drop-off: Updates the current passenger count.
- Capacity Constraint: Passenger count must never exceed
  the vehicle's maximum capacity.
- Early Termination: Returns false immediately when
  capacity is exceeded.
- Location-Based Processing: Evaluates all trips at each
  location.

Complexity Variables:
- M = Number of trips.
- D = Maximum destination location.

Optimization:
A more efficient approach uses a difference array:
- Add passengers at each pickup location.
- Subtract passengers at each drop-off location.
- Calculate a running prefix sum to track passengers.

This reduces the time complexity to O(M + D).

------------------------------------------------------------
*/

class Solution {
public:
    bool carPooling(vector<vector<int>>& trips, int capacity) {
        int m=trips.size();
        //Current Passengers counter
        int CurrPsngrs=0;
        int maxKms=0;

        // Find maximum destination
        for(int i=0;i<m;i++){
            maxKms=max(maxKms,trips[i][2]);
        }

        //Location Counter and Increment
        for(int location=0;location<=maxKms;location++){

            for(int j=0;j<m;j++){
                //Pickup Condition
                if(trips[j][1]==location){
                    CurrPsngrs+=trips[j][0];
                }
                //Dropoff Condition
                if(trips[j][2]==location){
                    CurrPsngrs-=trips[j][0];
                } 
            }
            //Seat Availability check
            if(CurrPsngrs>capacity){
                return 0;
            }
        }
        return 1;
    }
};