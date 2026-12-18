# CIS-277 Assignment 8: Campus Help Desk Dispatch

## Student

Robeul Nadem

## Design

The program builds a max-heap from the supplied room records.

Higher request counts have higher priority. When counts match,
the alphabetically earlier location comes first. If both counts
and locations match, the smaller room ID comes first.

The heap is built from the last parent back to the root. Each
removal saves the root, replaces it with the last record, shrinks
the vector, and repairs the heap using iterative sift-down.
Whole records move together.

## How to Compile

Compile the demonstration:

```bash
clang++ -std=c++23 -Wall -Wextra -pedantic main.cpp RoomDispatch.cpp -o dispatch
```

Compile the student test:

```bash
clang++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp RoomDispatch.cpp -o student_tests
```

## How to Run

```bash
./dispatch
./student_tests
CXX=clang++ python3 validate.py
```
## Student Test Prediction

My test includes one room with 9 requests, three rooms with 5
requests, and one room with 0 requests.

Expected dispatch order:

1. ID 17, Tutoring, 9 requests
2. ID 24, Computer Lab, 5 requests
3. ID 10, Library, 5 requests
4. ID 31, Library, 5 requests
5. ID 0, empty location, 0 requests

Request count comes first. At 5 requests, Computer Lab comes before
Library. Between the Library records, ID 10 comes before ID 31.
## Heap and First Dispatch Trace

After building the heap, the request counts are:

```text
[9, 7, 6, 5, 2, 3, 4]
```

The built tree is shown as ID(requests):

```text
             10(9)
           /       \
       11(7)       52(6)
       /   \       /   \
   31(5) 24(2) 17(3) 40(4)
```

First dispatch:

1. Save the root: ID 10, Library, 9 requests.
2. Move the last record, ID 40 with 4 requests, to the root.
3. Remove the last vector element.

Counts before repair:

```text
[4, 7, 6, 5, 2, 3]
```

Compare the root's children, 7 and 6. Swap 4 with 7:

```text
[7, 4, 6, 5, 2, 3]
```

Now compare 4 with its children, 5 and 2. Swap 4 with 5:

```text
[7, 5, 6, 4, 2, 3]
```

Repair stops because 4 has no children. The new root is ID 11,
Cafeteria, with 7 requests.

The removed Library record is returned to the caller. It no longer
appears in the vector because its root position was replaced and
the vector was shortened.

## Test Results

The demonstration produced:

```text
10 | Library | 9
11 | Cafeteria | 7
52 | Media Center | 6
```

The student tie test matched the predicted ID order:
17, 24, 10, 31, 0.

It checked every returned record, the remaining heap after each
dispatch, full draining, and empty removal. All checks passed.

The public validator reported 9/9 checks passed and exited with
code 0.

## Cost

Building the heap takes O(n) record comparisons. Most parents are
near the leaves and need only a short repair.

Each take follows one downward path, taking O(log n) comparisons.
Both operations use O(1) extra record slots and no recursive stack.

Serving three rooms takes O(n + 3 log n) comparisons, which can use
fewer operations than sorting all n rooms in O(n log n).
## Sources and AI Use

I used the instructor's starter headers, demonstration, and public
validator. CampusSort.h supplies the RoomRecord type from Assignment 7.
This lab does not use the sorting implementation.

I used ChatGPT to help write the priority comparison, bottom-up heap
build, iterative sift-down, removal function, student test, and README.

During setup, implementation code was placed in the header while the
.cpp file still contained the starter functions. I corrected the file
contents and renamed the student test file to match the build command.

I verified the program by running the demonstration, my tie test, and
the public validator. The demonstration matched the required output,
the student test passed, and all nine public checks passed.

The tie test checked that Computer Lab comes before Library at equal
request counts, and Library ID 10 comes before ID 31. I still need
practice tracing the swaps and explaining the bottom-up build cost.