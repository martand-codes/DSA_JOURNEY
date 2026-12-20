/*
------------------------------------------------------------
Problem : LeetCode 721 - Accounts Merge
Pattern : Disjoint Set Union (DSU) / Union-Find + Hashing + Sorting

Time Complexity :
O(N * E * α(N) + E log E)

- N = Number of accounts.
- E = Total number of email addresses across all accounts.
- α(N) = Inverse Ackermann function, nearly constant.
- Processing all emails and performing DSU operations takes O(E * α(N)).
- Sorting merged email groups takes O(E log E) in the worst case.

Space Complexity :
O(N + E)

- DSU parent and rank arrays require O(N) space.
- Email-to-account hash map requires O(E) space.
- Merged email groups and result require O(E + N) space.

Idea:
1. Initialize a DSU structure with one node for every account.
   Initially, each account belongs to its own connected component.

2. Maintain an unordered_map<string, int> called emailToAccount.
   It stores the first account index associated with each email.

3. Traverse every account and its email addresses:
   - If an email is encountered for the first time, map it to
     the current account index.
   - If the email already exists, union the current account
     with the account previously associated with that email.

4. After processing all accounts, accounts sharing one or more
   emails will belong to the same DSU component.

5. Create mergedEmails to group emails by their DSU root:
   - Iterate through emailToAccount.
   - Find the ultimate parent of the account associated with
     each email.
   - Add the email to mergedEmails[root].

6. Traverse all DSU roots:
   - Skip components without emails.
   - Sort the emails lexicographically.
   - Create a merged account using the name of the root account.
   - Append all sorted emails to that account.

7. Return the final merged account list.

Key Insight:
An email address acts as a connection between accounts.

If two accounts contain the same email, they must belong to
the same connected component. DSU efficiently combines these
accounts, allowing all indirectly connected accounts to be
merged as well.

Important Concepts:
1. Disjoint Set Union (DSU):
   Maintains connected components using parent and rank arrays.

2. Path Compression:
   Makes find() operations nearly constant by directly connecting
   visited nodes to their ultimate representative.

3. Union by Rank:
   Attaches the shorter-rank tree below the taller-rank tree,
   keeping the DSU structure shallow.

4. Hash Map:
   Maps each email to an account index, allowing efficient
   duplicate-email detection.

5. Connected Components:
   Accounts are merged even when they do not directly share
   an email, as long as they are connected through other accounts.

6. Lexicographical Sorting:
   Emails inside every merged account must be returned in
   sorted order.

7. Account Name:
   The DSU representative's account name is used for the
   merged component. The problem guarantees that accounts
   belonging to the same person have the same name.

Complexity Variables:
- N = Number of accounts.
- E = Total number of email entries across all accounts.
- α(N) = Inverse Ackermann function.
- Sorting all merged email groups costs at most O(E log E).

------------------------------------------------------------
*/


class DSU {
    public:
        vector<int> par;
        vector<int> rank;

        DSU(int n) {
            par.resize(n);
            rank.resize(n, 0); //Initialized Every Rank with 0
            for(int  i =0 ; i < n; i++) {
                par[i] = i; // At start every element is the parent of itself
            }
        }
        int find(int x) {
            if(par[x] == x) {
                return x;
            }
            return par[x] = find(par[x]); // Path Compression
        }

        void unionByRank(int a, int b) {
            int parA = find(a);
            int parB = find(b);

            if(parA == parB) {
                return;
            }
            if(rank[parA] == rank[parB]) {
                par[parB] = parA;
                rank[parA]++;
            } else if(rank[parA] > rank[parB]) {
                par[parB] = parA;
            } else {
                par[parA] = parB;
            }
        }
    };

class Solution {
public:

    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n = accounts.size();
        DSU dsu(n);
        unordered_map<string, int> emailToAccount;
        for (int i = 0; i < n; i++) {
            for (int j = 1; j < accounts[i].size(); j++) {
                string email = accounts[i][j];
                if (!emailToAccount.count(email)) {
                    emailToAccount[email] = i;
                } else {

                    dsu.unionByRank(i, emailToAccount[email]);
                }
            }
        }

        vector<vector<string>> mergedEmails(n);

        for (pair<const string, int>& entry : emailToAccount) {
            string email = entry.first;
            int accountIdx = entry.second;
            int root = dsu.find(accountIdx);
            mergedEmails[root].push_back(email);
        }
        vector<vector<string>> result;
        for (int i = 0; i < n; i++) {
            if (mergedEmails[i].empty()) {
                continue; 
            }
            sort(mergedEmails[i].begin(), mergedEmails[i].end());
            vector<string> mergedAccount;
            mergedAccount.push_back(accounts[i][0]); 
            for (int j = 0; j < mergedEmails[i].size(); j++) {
                mergedAccount.push_back(mergedEmails[i][j]);
            }
            result.push_back(mergedAccount);
        }
        return result;
    }
};