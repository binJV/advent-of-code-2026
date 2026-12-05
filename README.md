Advent Of Code 2026 (C++)

Day 1:

Part 1) This is a pretty simple problem. The logic is to use a data structure that can store the (id, freq) pair. In C++, there are multiple ways of implementing this (pair with custom sort, map, priority_queue to name a few).

Part 2) A custom sort on (id, freq) pair in ascending order of freq would do the job.



Day 2:

Part 1) Number the colors 0 to 5 in roygbv order. The distance from color a to color b is the number of forward steps around the cycle, (b − a + 6) % 6, with 0 replaced by 6 because a repeated color means a full lap. Walk through the program starting at red and add up the distance of each move.

Part 2) Count how many times each color appears. Apply the following greedy algorithm: at each step, from the colors still available, pick the one farthest ahead of the current position, so the same color (6) comes first, then the one just behind (5), and so on. Add that distance, decrease its count, move there, and repeat until all counts reach zero. Each step checks only 6 colors, so this runs in O(6n).   



Day 3:

Part 1) A rather simple problem to find the number of squares in a grid with corners at # and the sides of the square is parallel to x and y axis. A pretty straightforward way is to check whether the pair (i, j) and (i, k) and (i+|j-k|, j) and (i+|j-k|, k) contain a #. Time complexity is O(n^3).

Part 2) A bit sophisticated but also a standard problem. You take a point (i, j) and a direction vector (a, b) (a >= 1 and b >= 0) such that the pair (i, j), (i+a, j+b), (i-b,j+a) and (i+a-b, j+a+b) all contain #. This naively makes the time complexity to about O(n^4) but with a constrained loop on a and b, specifically, looping a with the constraints i + a < n j + a < n, and b with the constraints b <= i && j + a + b < n avoids the extra # lookups, so the program runs much faster than the naive O(n⁴).Also, since each of the square is counted only once using this method, there is no need to divide the answer by 4 or smth. 




Day 4:

Part 1) A brute-forcey solution over all the values of p works. For each p, take the slices of the input strings of length p (after padding it with ? at the end, if necessary). Then you get this sort of m * p matrix, where m = n(padded length) / p. Then a value of p is valid if for all the entries in the matrix's column is either 1) all ? or 2) some of the entries are exactly one kind of non ? character. Overall complexity is about O(n^2)

Part 2) Since the size of input is 2e4, this algorithm would be fast enough (about a second in modern systems). 

(Pretty dissapointed that both parts were just the same algorithm but with different inputs).
(Edit: Claude says that there is an O(nlogn) algorith, but that requires FFT or NTT lolz, so I take back my disappointment.)




Day 5: 
Part 1) Easy recursion on a simple enough graph. 

Part 2) Another easy recursion but with different conditions. 

(Probably easiest so far for me) 







