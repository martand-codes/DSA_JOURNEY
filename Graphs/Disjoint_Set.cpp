/*
------------------------------------------------------------
Concept : Disjoint Set Union (DSU) / Union-Find
Pattern : Graph Connectivity + Path Compression
          + Union by Rank

Time Complexity :

find():
O(α(N)) amortized

unionByRank():
O(α(N)) amortized

- α(N) is the Inverse Ackermann Function, which grows
  extremely slowly and is practically constant.

Space Complexity :
O(N)

- parent[] stores the representative parent of each node.
- rank[] stores the approximate height of each tree.

Idea:

1. Initially, every element belongs to its own set.
   Therefore, parent[i] = i.

2. find(x):
   - Checks whether x is the representative of its set.
   - If parent[x] == x, return x.
   - Otherwise, recursively find the representative.
   - Update parent[x] directly to the representative.

   This optimization is called Path Compression.

3. unionByRank(a, b):
   - Find the representatives of both elements.
   - If both have the same representative, they already
     belong to the same set.
   - Otherwise, merge the two sets based on their ranks.

4. Union by Rank:
   - If both ranks are equal, attach one tree below the
     other and increment the surviving root's rank.
   - If rankA > rankB, attach rootB below rootA.
   - Otherwise, attach rootA below rootB.

Key Insight:
- find() identifies which connected component an element
  belongs to.
- Path Compression flattens the tree during find().
- Union by Rank attaches the shorter tree below the taller
  tree to prevent unnecessary tree height growth.
- Both optimizations together make DSU operations nearly
  constant time.

Important Corrections:
- The return type of find() must be int, not void.
- fin(b) is a typo; it should be find(b).
- par[A] should be parA.
- Check whether parA == parB before performing the union.
- rank[] should only be incremented when both root ranks
  are equal.

Corrected Implementation:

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
    }
    else if (rank[parA] > rank[parB]) {
        par[parB] = parA;
    }
    else {
        par[parA] = parB;
    }
}

Complexity Variables:
- N = Number of elements.
- α(N) = Inverse Ackermann Function.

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
            par[i] = i; // Initially, every node is its own parent
        }
    }

    int find(int x) {
        if (par[x] == x) {
            return x;
        }
        return par[x] = find(par[x]); // Path Compression
    }

    void unionByRank(int a, int b) {
        int parA = find(a);
        int parB = find(b);

        // Crucial check: if already in the same set, do nothing!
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