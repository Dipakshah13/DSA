# LeetCode 169 --- Majority Element

## Problem

Given an integer array `nums`, return the element that appears **more
than `n / 2` times**, where `n` is the size of the array.

A majority element is guaranteed to exist in this LeetCode problem.

Example:

``` text
nums = [3, 2, 3]
answer = 3
```

------------------------------------------------------------------------

# 1. Brute Force Approach

## Idea --- count every element

Take each element one by one and count how many times it appears in the
entire array.

-   If its count is greater than `n / 2`, that element is the majority
    element.
-   Otherwise, move to the next element.

## Code

``` cpp
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int n = nums.size();

        // Pick each element as the element we want to check.
        for (int i = 0; i < n; i++) {
            int count = 0;

            // Count how many times nums[i] appears in the array.
            for (int j = 0; j < n; j++) {
                if (nums[i] == nums[j]) {
                    count++;
                }
            }

            // More than half of the array means it is the majority.
            if (count > n / 2) {
                return nums[i];
            }
        }

        return -1; // Fallback; a majority is guaranteed by the problem.
    }
};
```

## Complexity

-   **Time:** `O(n²)` --- for each of the `n` elements, we scan the
    array again.
-   **Space:** `O(1)` --- we only use a few variables.

## How to explain this approach

"I check each element and count its occurrences by scanning the whole
array. If its frequency is greater than `n / 2`, I return it."

## How to move to the better solution

"This works, but I repeatedly count the same elements. I can avoid
recounting by storing each element's frequency in a HashMap."

------------------------------------------------------------------------

# 2. HashMap Approach

## Idea --- store element frequencies

Use a HashMap where:

-   **Key:** the array element.
-   **Value:** how many times that element appears.

First, build the frequency map. Then traverse the map and return the
element whose frequency is greater than `n / 2`.

## Code with comments

``` cpp
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int n = nums.size();

        // Key = array element, Value = frequency of that element.
        unordered_map<int, int> maj;

        // First loop: count the frequency of every element.
        for (int i = 0; i < n; i++) {
            maj[nums[i]]++;
        }

        // Second loop: check which element appears more than n / 2 times.
        for (auto i : maj) {
            int key = i.first;    // The actual array element.
            int value = i.second; // The frequency of that element.

            if (value > n / 2) {
                return key;
            }
        }

        return -1; // Fallback; a majority is guaranteed by the problem.
    }
};
```

## Why are there two loops?

1.  The first loop builds the frequency map.
2.  The second loop checks the stored frequencies to find the majority
    element.

## Complexity

-   **Time:** `O(n)` average --- one pass through the array to build the
    map, then one pass through the map. HashMap operations are average
    `O(1)`.
-   **Space:** `O(k)` --- the map stores `k` distinct elements. In the
    worst case, `k = n`, so space is `O(n)`.

## How to explain this approach

"I use a HashMap to store each number and its frequency. After counting,
I traverse the map and return the number whose frequency is greater than
`n / 2`."

## How to move to the optimized solution

"The HashMap solution is faster than brute force, but it needs extra
space to store frequencies. Can we solve the problem in one pass using
only a few variables? Yes --- using the Boyer--Moore Voting Algorithm."

------------------------------------------------------------------------

# 3. Optimized Approach --- Boyer--Moore Voting Algorithm

## Main intuition --- majority cancels out other elements

Imagine that every different element cancels out one occurrence of the
current candidate.

Because the majority element appears **more than all other elements
combined**, it cannot be completely cancelled out. It will remain as the
final candidate.

We only need two variables:

-   `candidate` --- the current possible majority element.
-   `count` --- its current vote balance.

## Rules

Traverse the array from left to right:

1.  If `count == 0`, choose the current element as the new candidate.
2.  If the current element equals the candidate, increase `count`.
3.  Otherwise, decrease `count`.

At the end, the candidate is the majority element. This works directly
because LeetCode 169 guarantees that a majority element exists.

## Code with comments

``` cpp
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int candidate = 0;
        int count = 0;

        for (int i = 0; i < nums.size(); i++) {

            // If there are no votes left, choose a new candidate.
            if (count == 0) {
                candidate = nums[i];
            }

            // Same as candidate: add one vote.
            if (nums[i] == candidate) {
                count++;
            }
            // Different element: cancel one vote.
            else {
                count--;
            }
        }

        // A majority element is guaranteed to exist in this problem.
        return candidate;
    }
};
```

## Small dry run

Input:

``` text
nums = [3, 2, 3]
```

  Current element     Candidate   Count What happens?
  ----------------- ----------- ------- ----------------------------------------------------
  3                           3       1 Count is 0, choose 3; matching element adds a vote
  2                           3       0 Different element cancels one vote
  3                           3       1 Count is 0, choose 3; matching element adds a vote

Final candidate = `3`.

## Complexity

-   **Time:** `O(n)` --- one traversal of the array.
-   **Space:** `O(1)` --- only `candidate` and `count` are used.

## How to explain this approach

"I use Boyer--Moore Voting. I maintain a candidate and a count. Matching
elements increase the count, different elements decrease it. When the
count becomes zero, I select a new candidate. Since the majority element
appears more than all other elements combined, it survives the
cancellation process."

------------------------------------------------------------------------

# 4. Compare all three approaches

  Approach       Time Complexity   Space Complexity
  -------------- ----------------- ----------------------
  Brute Force    `O(n²)`           `O(1)`
  HashMap        `O(n)` average    `O(k)`, worst `O(n)`
  Boyer--Moore   `O(n)`            `O(1)`

## Final learning

-   **Brute Force:** count each element by scanning the array
    repeatedly.
-   **HashMap:** store frequencies so you do not need to recount
    elements.
-   **Boyer--Moore:** use cancellation to find the majority candidate
    without storing frequencies.

**Best solution for LeetCode 169:** Boyer--Moore Voting Algorithm ---
`O(n)` time and `O(1)` extra space.

> Important: Boyer--Moore as written above relies on the problem's
> guarantee that a majority element exists. If a problem does not
> guarantee one, make a second pass to verify that the candidate occurs
> more than `n / 2` times.
