// Locking and Unlocking of Resources arranged in the form of n-Ary Tree
https://www.geeksforgeeks.org/locking-and-unlocking-of-resources-in-the-form-of-n-ary-tree/

// Given a world map in the form of a Generic M-ary Tree consisting of N nodes and an array of queries[],
// implement the functions Lock, Unlock and Upgrade for the hierarchical tree:
//
// 1. Lock(X, uid): Lock takes exclusive access to the subtree rooted at X. Once Lock(X, uid) succeeds,
//    lock(A, any user) should fail where A is a descendant of X, and lock(B, any user) should fail where
//    X is a descendant of B. It returns false if X is already locked or the lock cannot be acquired.
//
// 2. Unlock(X, uid): Unlocks the node X if it was locked by the same uid. Returns true if successful.
//
// 3. Upgrade(X, uid): The user uid can upgrade their lock to an ancestor node X. It is only possible if
//    X is not locked, X has at least one locked descendant, and ALL locked descendants of X are locked
//    by the same user uid. On success all descendants are unlocked and X is locked by uid.
//
// Each query is of the form (opcode, node, uid): opcode 1 = Lock, 2 = Unlock, 3 = Upgrade.
// Print true / false for every query.

// Example:
// Input: N = 7, M = 2, nodes = ['World', 'Asia', 'Africa', 'China', 'India', 'SouthAfrica', 'Egypt'],
//        queries = ['1 China 9', '1 India 9', '3 Asia 9', '2 India 9', '2 Asia 9']
// Output: true true true false true
//
//              World
//            /       \
//         Asia      Africa
//        /    \     /     \
//     China India SouthAfrica Egypt
//
// Explanation:
// Lock(China, 9)   -> true  (China locked by 9)
// Lock(India, 9)   -> true  (India locked by 9)
// Upgrade(Asia, 9) -> true  (all locked descendants of Asia belong to 9; China & India unlocked, Asia locked)
// Unlock(India, 9) -> false (India is no longer locked)
// Unlock(Asia, 9)  -> true

// Similar LeetCode problem: 1993. Operations on Tree

//solution:
