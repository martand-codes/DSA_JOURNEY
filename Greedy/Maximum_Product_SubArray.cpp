/*
------------------------------------------------------------
Problem : 152. Maximum Product Subarray
Pattern : Dynamic Programming / Kadane's Algorithm Variation

Time Complexity :
O(N), where N is the number of elements.
The array is traversed exactly once.

Space Complexity :
O(1), because only three variables are maintained.

Idea:
1. Initialize three variables using the first element:
   - maximumProduct: Maximum product ending at the current
     position.
   - minimumProduct: Minimum product ending at the current
     position.
   - answer: Maximum product found so far.

2. Traverse the array starting from index 1.

3. For every element:
   - Store the current element in currentProduct.
   - If currentProduct is negative, swap maximumProduct
     and minimumProduct.

4. Update maximumProduct:
   maximumProduct = max(currentProduct,
                        currentProduct * maximumProduct)

5. Update minimumProduct:
   minimumProduct = min(currentProduct,
                        currentProduct * minimumProduct)

6. Update the global answer:
   answer = max(answer, maximumProduct)

7. Return answer after processing the entire array.

Key Insight:
Unlike the standard Maximum Subarray problem, a negative
number can turn the smallest negative product into the
largest positive product.

Therefore, at every position, both the maximum and minimum
products ending at that position must be maintained.

When the current element is negative, swapping the two
values accounts for the reversal of their roles.

Mathematical Relationship:
Maximum product ending here =
max(current element,
    current element * previous maximum,
    current element * previous minimum)

Minimum product ending here =
min(current element,
    current element * previous maximum,
    current element * previous minimum)

Important Concepts:
1. Dynamic Programming:
   The current maximum and minimum products depend on
   the previous position's maximum and minimum products.

2. Negative Number Handling:
   Multiplying by a negative number reverses the ordering:
   - Maximum can become minimum.
   - Minimum can become maximum.

3. Swap Optimization:
   When the current element is negative, swapping the
   maximum and minimum variables handles this reversal
   without explicitly calculating all three possibilities.

4. Subarray Restart:
   Taking max(currentProduct, currentProduct * maximumProduct)
   allows a new subarray to begin at the current position.

5. Global Maximum:
   answer stores the best product encountered anywhere
   in the array, including products from previous positions.

Complexity Variables:
- N: Number of elements in the input array.
- Each element requires constant-time operations.
- DP state variables: 3.
- Auxiliary space: O(1).

------------------------------------------------------------
*/

class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int maximumProduct = nums[0];
        int minimumProduct = nums[0];
        int answer = nums[0];

        for(int i = 1; i < nums.size(); i++) {
            int currentProduct = nums[i];
            if(currentProduct < 0){
                swap(maximumProduct, minimumProduct);
            }
            maximumProduct = max(currentProduct , currentProduct * maximumProduct);
            minimumProduct = min(currentProduct, currentProduct * minimumProduct);
            answer = max(answer, maximumProduct);
        }
        return answer;
    }
};