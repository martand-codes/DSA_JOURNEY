/*
------------------------------------------------------------
Problem : 355. Design Twitter
Pattern : Hash Map / Max-Heap (Priority Queue) / Design

Time Complexity :

1. postTweet():
   O(1)
   - Appending a tweet to the user's vector takes O(1)
     amortized time.

2. getNewsFeed():
   O(T log T)
   - T represents the total number of tweets belonging to
     the user and all their followees.
   - Inserting T tweets into the max-heap takes O(T log T).
   - Extracting the latest 10 tweets takes O(10 log T).

3. follow():
   O(F)
   - Checks whether the followee already exists using
     linear search.
   - F represents the number of users being followed.

4. unfollow():
   O(F)
   - Searches for the follower's follow list and removes
     the specified followee using linear operations.

Space Complexity : O(U + T + F)
- U = Number of users.
- T = Total number of stored tweets.
- F = Total number of follow relationships.
- Tweets and follow relationships are stored in maps
  containing vectors.

Idea:
1. Maintain two maps:
   - mpp1: Maps each userId to their tweets.
     Each tweet stores {tweetId, timestamp}.
   - mpp2: Maps each followerId to the list of users
     they follow.

2. Maintain a global timestamp:
   - Initialize time to 0.
   - Every newly posted tweet receives the current timestamp.
   - Increment the timestamp after posting.
   - This provides a way to determine tweet recency.

3. postTweet(userId, tweetId):
   - Insert the tweet ID and current timestamp into the
     corresponding user's tweet vector.
   - Increment the global timestamp.

4. getNewsFeed(userId):
   - Create a max-heap storing {timestamp, tweetId}.
   - Insert all tweets posted by the user.
   - Insert all tweets posted by their followees.
   - Since the heap prioritizes the largest timestamp,
     the most recent tweet remains at the top.
   - Extract tweets until either the heap becomes empty
     or 10 tweets have been collected.
   - Return the resulting news feed.

5. follow(followerId, followeeId):
   - Prevent a user from following themselves.
   - Check whether the followee is already present.
   - If not, add the followee to the follower's list.

6. unfollow(followerId, followeeId):
   - Check whether the follower exists in the map.
   - Remove the specified followee from their follow list.

Key Insight:
A global timestamp establishes a chronological ordering
across tweets posted by different users.

A max-heap uses this ordering to retrieve the 10 most
recent tweets efficiently without explicitly sorting
the combined tweet collection.

Important Concepts:
- Hash Map: Maintains user-to-tweet and follower-to-followee
  relationships.
- Max-Heap: Retrieves tweets in descending timestamp order.
- Global Timestamp: Provides a unique chronological ordering
  of all posted tweets.
- Vector: Stores tweets and follow relationships.
- Duplicate Prevention: Avoids adding the same followee
  multiple times.
- Self-Follow Prevention: Prevents users from following
  themselves.
- Top-K Retrieval: Only the latest 10 tweets are required.

Complexity Variables:
- U = Number of users.
- T = Total number of tweets considered in a news feed.
- F = Number of followees maintained by a user.
- K = Maximum number of tweets returned (K = 10).

Implementation Note:
This implementation inserts every relevant tweet into the
max-heap before extracting the latest 10.

A more optimized approach uses a min-heap of size 10 or
a k-way merge of individual users' tweet histories, avoiding
the need to insert every relevant tweet into the heap.

------------------------------------------------------------
*/

class Twitter {
public:

    // userId -> {tweetId, timestamp}
    map<int, vector<pair<int,int>>> mpp1;

    // followerId -> list of followees
    map<int, vector<int>> mpp2;

    int time;

    Twitter() {
        // Global timestamp taaki latest tweet identify kar sake
        time = 0;
    }
    
    void postTweet(int userId, int tweetId) {
        mpp1[userId].push_back({tweetId, time});

        // Agle tweet ke liye timestamp increase
        time++;
    }
    
    vector<int> getNewsFeed(int userId) {
        // Max heap: sabse latest timestamp wala tweet top par rahega
        priority_queue<pair<int,int>> maxHeap;  // {timestamp, tweetId}

        // Pehle user ke khud ke tweets heap me daalo
        for(auto &tweet : mpp1[userId])
        {
            int tid = tweet.first;
            int timestamp = tweet.second;

            maxHeap.push({timestamp, tid});
        }

        // User jin logon ko follow karta hai, unke tweets bhi heap me daalo
        for(int followee : mpp2[userId])
        {
            for(auto &tweet : mpp1[followee])
            {
                maxHeap.push({tweet.second, tweet.first});
            }
        }

        vector<int> res;

        // Heap se latest 10 tweets nikal lo
        while(!maxHeap.empty() && res.size() < 10)
        {
            res.push_back(maxHeap.top().second);
            maxHeap.pop();
        }

        return res;
    }
    
    void follow(int followerId, int followeeId) {
        // Khud ko follow karne ki zarurat nahi
        if(followerId == followeeId) return;

        auto &vec = mpp2[followerId];

        // Agar pehle se follow nahi kar raha, tabhi followee add karo
        if(find(vec.begin(), vec.end(), followeeId) == vec.end())
        {
            vec.push_back(followeeId);
        }
    }
    
    void unfollow(int followerId, int followeeId) {
        auto it = mpp2.find(followerId);

        if(it != mpp2.end())
        {
            auto& vec = it->second;

            // Followee ko follow list se remove kar do
            vec.erase(remove(vec.begin(), vec.end(), followeeId), vec.end());
        }
    }
};

/**
 * Your Twitter object will be instantiated and called as such:
 * Twitter* obj = new Twitter();
 * obj->postTweet(userId,tweetId);
 * vector<int> param_2 = obj->getNewsFeed(userId);
 * obj->follow(followerId,followeeId);
 * obj->unfollow(followerId,followeeId);
 */