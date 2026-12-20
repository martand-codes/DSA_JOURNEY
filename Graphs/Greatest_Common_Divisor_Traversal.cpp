/*
------------------------------------------------------------
Problem : LeetCode 2709 - Greatest Common Divisor Traversal
Pattern : Disjoint Set Union (DSU) / Union-Find + Prime Factorization + Hashing

Time Complexity :
O(N * √M + E * α(N) + N * α(N))

- N = Number of elements in nums.
- M = Maximum value in nums.
- E = Total number of distinct prime-factor occurrences processed.
- Factoring each number takes O(√M) in the worst case.
- Each factor lookup and DSU union operation takes nearly
  constant amortized time.
- Final connectivity verification takes O(N * α(N)).

Space Complexity :
O(N + P)

- DSU parent and rank arrays require O(N) space.
- factorToIndex stores at most P distinct prime factors.
- P = Number of distinct prime factors across all numbers.
- Therefore, auxiliary space is O(N + P).

Idea:
1. Initialize a DSU with N nodes, where each node represents
   an index in nums.

2. Handle the single-element case:
   - If N == 1, return true because the only element is
     already reachable from itself.

3. Create an unordered_map called factorToIndex:
   - Key: A prime factor.
   - Value: An index of a number containing that factor.

4. Traverse every number in nums:
   - If the number is 1, return false because 1 has no
     prime factors and cannot have a GCD greater than 1
     with any other number.

5. Extract the prime factors of the current number:
   - Try divisors from 2 while f * f <= val.
   - When f divides val, it is a prime factor.
   - If the factor has not been encountered before,
     store factorToIndex[f] = i.
   - Otherwise, union the current index with the index
     already associated with that factor.
   - Remove all occurrences of the factor from val to
     avoid processing the same prime factor multiple times.

6. After the loop:
   - If val > 1, the remaining value is a prime factor.
   - Process it using the same map and DSU union logic.

7. After processing all numbers, every pair of indices
   sharing a prime factor will belong to the same DSU component.

8. Find the representative of index 0.

9. Traverse all remaining indices:
   - If any index has a different representative,
     the graph is disconnected, so return false.

10. If every index belongs to the same component,
    return true.

Key Insight:
Two numbers have a GCD greater than 1 if and only if they
share at least one prime factor.

Instead of explicitly building a graph containing every
pair of numbers, use prime factors as connecting links.

Whenever two numbers share a prime factor, union their
indices. DSU automatically handles indirect connectivity.

For example:
nums = [6, 10, 15]

- 6 and 10 share factor 2.
- 6 and 15 share factor 3.
- 10 and 15 share factor 5.

All three indices become connected, so the answer is true.

Important Concepts:
1. Prime Factorization:
   Extracts the distinct prime factors of each number.

2. Disjoint Set Union:
   Maintains connected components efficiently.

3. Path Compression:
   Flattens the DSU tree during find() operations.

4. Union by Rank:
   Keeps the DSU trees shallow by attaching the smaller-rank
   tree below the larger-rank tree.

5. Factor-to-Index Mapping:
   Stores one representative index for every prime factor.
   Any later number containing that factor is connected
   to the stored index.

6. Transitive Connectivity:
   Numbers do not need to share a factor directly.
   They only need to be connected through a chain of numbers.

7. Special Case - Number 1:
   If N > 1 and nums contains 1, traversal is impossible
   because 1 cannot share a GCD greater than 1 with another
   number.

Complexity Variables:
- N = Number of elements in nums.
- M = Maximum value in nums.
- P = Number of distinct prime factors encountered.
- E = Total number of distinct prime-factor occurrences
      across all numbers.
- α(N) = Inverse Ackermann function, nearly constant.

------------------------------------------------------------
*/


class DSU {
public:
    vector<int> par;
    vector<int> rank;

    DSU(int n) {
        par.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++) {
            par[i] = i;
        }
    }

    int find(int x) {
        if (par[x] == x) {
            return x;
        }
        return par[x] = find(par[x]);
    }

    void unionByRank(int a, int b) {
        int parA = find(a);
        int parB = find(b);

        if (parA == parB) {
            return;
        }

        if (rank[parA] == rank[parB]) {
            par[parB] = parA;
            rank[parA]++;
        } else if (rank[parA] > rank[parB]) {
            par[parB] = parA;
        } else {
            par[parA] = parB;
        }
    }
};

class Solution {
public:
    bool canTraverseAllPairs(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) {
            return true;
        }

        DSU dsu(n);
        unordered_map<int, int> factorToIndex;

        for (int i = 0; i < n; i++) {
            if (nums[i] == 1) {
                return false;
            }
            int val = nums[i];
            for (int f = 2; f * f <= val; f++) {
                if (val % f == 0) {
                    if (!factorToIndex.count(f)) {
                        factorToIndex[f] = i;
                    } else {
                        dsu.unionByRank(i, factorToIndex[f]);
                    }
                    while (val % f == 0) {
                        val /= f;
                    }
                }
            }
            if (val > 1) {
                if (!factorToIndex.count(val)) {
                    factorToIndex[val] = i;
                } else {
                    dsu.unionByRank(i, factorToIndex[val]);
                }
            }
        }
        int root = dsu.find(0);
        for (int i = 1; i < n; i++) {
            if (dsu.find(i) != root) {
                return false;
            }
        }

        return true;
    }
};