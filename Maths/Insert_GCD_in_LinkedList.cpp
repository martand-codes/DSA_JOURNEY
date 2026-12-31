/*
------------------------------------------------------------
Problem : 2807. Insert Greatest Common Divisors in Linked List
Pattern : Linked List / Mathematics / GCD

Time Complexity : O(N * log V)
- Traverse the linked list once, processing every adjacent
  pair of original nodes.
- Calculating GCD using Euclid's algorithm takes O(log V),
  where V is the maximum node value.
- Inserting each new node takes O(1).
- Therefore, total time complexity is O(N log V).

Space Complexity : O(N)
- N new nodes are inserted between the original nodes.
- Auxiliary space excluding the newly allocated nodes is O(1).

Idea:
1. Handle edge cases:
   - If the linked list is empty or contains only one node,
     return the original head.

2. Initialize a current pointer at the head.

3. Traverse the linked list while the current node and
   its next node exist:
   - Calculate the GCD of their values using std::gcd().
   - Create a new node containing the calculated GCD.
   - Connect the new node to the current node's next node.
   - Update the current node's next pointer to the new node.

4. Move the current pointer to the original next node
   using new_node->next.

5. Continue until every pair of adjacent original nodes
   has been processed.

6. Return the original head.

Key Insight:
For every pair of adjacent original nodes, insert a new
node containing their GCD.

Moving the current pointer to new_node->next ensures that
the newly inserted node is skipped, preventing unnecessary
processing of newly created nodes.

Important Concepts:
- Linked List Traversal: Processes adjacent nodes.
- std::gcd(): Calculates the greatest common divisor
  using the Euclidean algorithm.
- Node Insertion: Inserts a node between two existing nodes.
- Pointer Manipulation: Updates next pointers without
  rebuilding the linked list.
- In-Place Modification: Preserves the original nodes
  while inserting additional nodes.
- Edge Cases: Handles empty and single-node linked lists.

Complexity Variables:
- N = Number of nodes in the original linked list.
- V = Maximum value among the original node values.

------------------------------------------------------------
*/

class Solution {
public:
    ListNode* insertGreatestCommonDivisors(ListNode* head) {
        if (head == nullptr || head->next == nullptr) {
            return head;
        }
        ListNode* curr = head;
        while (curr != nullptr && curr->next != nullptr) {
            int gcd_val = std::gcd(curr->val, curr->next->val);
            ListNode* new_node = new ListNode(gcd_val);
            new_node->next = curr->next;
            curr->next = new_node;
            curr = new_node->next;
        }
        
        return head;
    }
};