# Test Cases - Wedding Planning Coordinator

Each test is a menu input file. Run from the project folder:

```
out\x64\Debug\WeddingPlanning.exe < Tests\testN_<topic>_input.txt
```

The saved real output of each run is `testN_<topic>_output.txt`. Every Actual Result below is copied from these files.

## Files

| File | Cases | What it covers |
|---|---|---|
| test1_bookings_input.txt | 1-11 | BST: empty tree, single booking, duplicate ID, traversals, search, update, delete (leaf, one child, two children) |
| test2_tasks_input.txt | 12-22 | Linked list: empty list, missing booking, duplicate task ID, duplicate service (letter case), 4 tasks per booking, full list (10), booking with tasks cannot be deleted |
| test3_queue_input.txt | 23-28 | Circular queue: empty queue, front, full queue (5), FIFO confirmation, wrap-around |
| test4_stack_input.txt | 29-35 | Stack: empty stack, waiting task cannot be changed, change vendor, cancel, undo, full history drops the oldest, LIFO order |
| test5_undo_rules_input.txt | 36-42 | Undo safety: task ID reused, booking full, duplicate service, list full, queue full, booking ID reused after delete, history removed on cancel |
| test6_sort_search_input.txt | 43-49 | Insertion Sort and Binary Search by service: empty, all matches, letter case, one match, not found |
| test7_workflow_input.txt | 50-50 | Full workflow: booking -> tasks -> confirm in order -> change -> undo -> search -> summary |
| test8_validation_input.txt | 51-55 | Input validation: letters, decimals, two numbers, overflow, empty line, very long line, ranges, one-word names, letter case |
| test9_eof_input.txt | 56-56 | End of input in the middle of an operation |
| test10_empty_input.txt | 57-57 | Empty input file |

## Test Table

| # | Test | Type | Input | Expected | Actual Result | Pass/Fail |
|---|---|---|---|---|---|---|
| 1 | Empty BST: show, search, delete, update | Edge | 5, 4, 3, 2 with no bookings | A message for each, nothing changes | "No bookings yet." | Pass |
| 2 | Add the first booking (single element) | Edge | 1, 50, ahmed, 120, 300, then 5 | Booking added; all traversals show only 50 | "Booking 50 added." "Inorder:   50" "Bookings: 1 | Tree height: 1" | Pass |
| 3 | Duplicate booking ID | Edge | 1, 50 | Refused with a message | "Booking ID 50 already exists. Duplicate IDs are not allowed." | Pass |
| 4 | Add 7 bookings and show traversals | Normal | 1 with IDs 30, 70, 20, 40, 60, 80, 65, then 5 | Correct inorder, preorder and postorder | "Inorder:   20 30 40 50 60 65 70 80" "Preorder:  50 30 20 40 70 60 65 80" "Postorder: 20 40 30 65 60 80 70 50" "Tree height: 4" | Pass |
| 5 | Search booking (found) | Normal | 4, 40 | Booking shown with its tasks | "Booking 40: Mostafa | Day 90 | Guests: 220" "No tasks for this booking." | Pass |
| 6 | Search booking (not found) | Edge | 4, 99 | Not found message | "Booking 99 not found." | Pass |
| 7 | Update couple, day and guests | Normal | 2, 40, 1, salma / 2, 40, 2, 200 / 2, 40, 3, 250 | Fields change, the ID does not | "Booking 40: Salma | Day 200 | Guests: 250" | Pass |
| 8 | Delete a leaf node | Normal | 3, 20 | Booking deleted | "Booking 20 deleted." | Pass |
| 9 | Delete a node with one child | Normal | 3, 60 | Booking deleted, child moves up | "Booking 60 deleted." | Pass |
| 10 | Delete the root (two children) | Normal | 3, 50, then 5 | Successor 65 becomes the root | "Booking 50 deleted." "Inorder:   30 40 65 70 80" "Preorder:  65 30 40 70 80" | Pass |
| 11 | Delete a missing booking | Edge | 3, 99 | Not found message | "Booking 99 not found." | Pass |
| 12 | Empty list: add task, show and search tasks | Edge | 6, 8, 7 with no data | Messages, nothing changes | "No bookings yet. Add a booking first." "No tasks yet." | Pass |
| 13 | Task for a missing booking (rule) | Integration | 6, 99 | Refused: the booking must exist in the BST | "Booking 99 not found." | Pass |
| 14 | Add a task | Normal | 6, 10, 1, taste, catering | Task added as Pending and enqueued | "Task 1 added. Waiting for vendor confirmation (queue 1 / 5)." | Pass |
| 15 | Duplicate task ID | Edge | 6, 10, 1 | Refused | "Task ID 1 already exists. Duplicate IDs are not allowed." | Pass |
| 16 | Same service with other letter case | Edge | 6, 10, 3, other, cAtErInG | Refused as a duplicate service | "Booking 10 already has a Catering task." | Pass |
| 17 | Booking already has 4 tasks | Edge | 6, 10 after 4 tasks | Refused | "Booking 10 already has 4 tasks (the maximum)." | Pass |
| 18 | Show all tasks and tasks of a booking | Normal | 8, then 9, 10 | Tasks listed in the order added | "Task 1 | Booking 10 | Catering | Vendor: Taste | Pending" "Tasks: 4 / 10" "Tasks: 4 / 4" | Pass |
| 19 | Search task (found / not found) | Normal | 7, 3 / 7, 50 | Task shown / not found | "Task 3 | Booking 10 | Hall | Vendor: Royal | Pending" "Task 50 not found." | Pass |
| 20 | Delete a booking that has tasks (rule) | Integration | 3, 10 | Refused | "Booking 10 still has 4 task(s). Cancel them first." | Pass |
| 21 | Task list full | Edge | 6 after 10 tasks | Refused | "Task list is full (10 / 10)." | Pass |
| 22 | Summary of all counts | Normal | 20 | Counts of every structure | "Tasks (Linked List):    10 / 10 (5 confirmed, 5 pending)" "Waiting (Queue):        5 / 5" | Pass |
| 23 | Empty queue: confirm, front, show | Edge | 10, 11, 12 with no tasks | Messages, nothing changes | "No vendors are waiting for confirmation." "Queue is empty. No vendors are waiting." | Pass |
| 24 | Show queue and front | Normal | 21, 12, 11 | Tasks 4 and 5 waiting, 4 at the front | "Front -> [Task 4] [Task 5] <- Rear" "Next to confirm:" "Task 4 | Booking 70 | Flowers | Vendor: Bloom | Pending" | Pass |
| 25 | Full queue refuses a new task | Edge | 3 more tasks, then 12, 6 | Queue 5 / 5; new task refused | "Size: 5 / 5 (front index 0, rear index 4)" "Confirmation queue is full (5 / 5). Confirm a vendor first." | Pass |
| 26 | Confirm in FIFO order | Normal | 10, 10 | Task 4 first, then task 5 | "Vendor Bloom confirmed for task 4 (Flowers, booking 70)." "Vendor Beats confirmed for task 5 (Music, booking 50)." | Pass |
| 27 | Circular wrap-around | Edge | 6, 90, 14, glow, lights, then 12 | Rear moves to index 0 | "Front -> [Task 11] [Task 12] [Task 13] [Task 14] <- Rear" "(front index 2, rear index 0)" | Pass |
| 28 | Confirm until the queue is empty | Normal | 10 five times, then 8 | Tasks 11-14 in order, then empty message | "Vendor Glow confirmed for task 14 (Lights, booking 90)." "No vendors are waiting for confirmation." "Task 14 | Booking 90 | Lights | Vendor: Glow | Confirmed" | Pass |
| 29 | Empty stack: undo, last change, history | Edge | 15, 16, 17 | Messages, nothing changes | "History is empty. Nothing to undo." "History is empty." | Pass |
| 30 | Change or cancel a waiting task (rule) | Integration | 21, 13, 4 / 14, 5 | Refused: confirm it first | "Task 4 is waiting for confirmation. Confirm it first." "Task 5 is waiting for confirmation. Confirm it first." | Pass |
| 31 | Change to the same vendor | Edge | 13, 1, royal | Nothing changes, nothing pushed | "The vendor is already Royal. Nothing changed." | Pass |
| 32 | Change vendor, peek, undo | Normal | 13, 1, palace / 16 / 15 | Old vendor restored | "Task 1: vendor changed from Royal to Palace." "Last change: Vendor change of task 1 (booking 50, Hall), old vendor: Royal" "Undo: task 1 vendor is back to Royal (was Palace)." | Pass |
| 33 | Cancel a task and undo the cancel | Integration | 14, 3 / 15 / 12 | Task back as Pending at the queue rear | "Task 3 cancelled." "Undo: task 3 restored. The vendor must confirm again (queue 3 / 5)." "Front -> [Task 4] [Task 5] [Task 3] <- Rear" | Pass |
| 34 | Full history drops the oldest | Edge | 6 vendor changes | Oldest record dropped with a message | "History is full. The oldest change was dropped: Vendor change of task 1 (booking 50, Hall), old vendor: Royal" "Size: 5 / 5" | Pass |
| 35 | Undo in LIFO order until empty | Normal | 15 six times | Newest change first, then empty message | "Undo: task 6 vendor is back to Delta (was Sigma)." "Undo: task 1 vendor is back to Alpha (was Beta)." "History is empty. Nothing to undo." | Pass |
| 36 | Undo cancel when the task ID is used again | Integration | 14, 3 / 6, 30, 3, new, catering / 15 | Refused and popped | "Undo refused: task ID 3 is used again by a new task." "The change was removed from history." | Pass |
| 37 | Undo cancel when the booking is full | Integration | 14, 1 / two new tasks for booking 50 / 15 | Refused | "Undo refused: booking 50 already has 4 tasks." | Pass |
| 38 | Undo cancel when the service exists again | Integration | 14, 2 / 14, 6 / 6, 30, 23, tune, music / 15 | Refused | "Undo refused: booking 30 already has a Music task." | Pass |
| 39 | Undo cancel when the list is full | Integration | 4 new tasks (10 / 10), then 15 | Refused | "Tasks: 10 / 10" "Undo refused: the task list is full." | Pass |
| 40 | Undo cancel when the queue is full | Integration | 10 / 14, 20 / 14, 21 / 6, 60, 28, mint, flowers / 15 | Refused | "Undo refused: the confirmation queue is full." | Pass |
| 41 | Delete booking, reuse its ID, undo | Integration | 14, 5 / 3, 50 / 17 / 1, 50, hassan, 33, 70 / 15 | History of booking 50 removed; undo cannot touch the new booking 50 | "2 old change record(s) of this booking were removed from history." "Booking 50 added." "History is empty. Nothing to undo." | Pass |
| 42 | Cancel removes older records of the task | Integration | 13, 4, petal / 14, 4 / 17 | Only the cancel record stays | "1 older change record(s) of task 4 were removed from history." "1. Cancel of task 4 (booking 70, Flowers, vendor Petal)" | Pass |
| 43 | Sort and search with no tasks | Edge | 18, 19 | Messages | "No tasks to sort." "No tasks yet." | Pass |
| 44 | Insertion Sort by service | Normal | 21, 18 | Catering, Flowers, Hall, Music, Music, Photography | "Tasks sorted by service (Insertion Sort):" "Task 6 | Booking 30 | Music | Vendor: Melody | Confirmed" | Pass |
| 45 | Binary Search with two matches | Normal | 19, music | Steps shown; both Music tasks found | "Step 1: low=0 high=5 mid=2 (Hall)" "Step 2: low=3 high=5 mid=4 (Music)" "Found 2 task(s) with service Music:" | Pass |
| 46 | Search with mixed letter case | Edge | 19, mUsIc | Same result as "music" | "Binary Search for Music in 6 sorted task(s):" | Pass |
| 47 | Binary Search with one match | Normal | 19, hall | Found in one step | "Found 1 task(s) with service Hall:" | Pass |
| 48 | Service not found | Edge | 19, cake / 19, zumba | Not found after the steps | "No task with service Cake." "Step 3: low=5 high=5 mid=5 (Photography)" "No task with service Zumba." | Pass |
| 49 | Load sample data twice | Edge | 21 when data exists | Refused | "Sample data can only be loaded when the program is empty." | Pass |
| 50 | Full workflow through all structures | Integration | booking 100, 4 tasks, 12, 10 x4, 13 (3, feast), 17, 15, 19 catering, 20 | Confirmed in order, change undone, Catering found | "Front -> [Task 1] [Task 2] [Task 3] [Task 4] <- Rear" "Vendor Palace confirmed for task 1 (Hall, booking 100)." "Undo: task 3 vendor is back to Taste (was Feast)." "Found 1 task(s) with service Catering:" "4 / 10 (4 confirmed, 0 pending)" | Pass |
| 51 | Bad menu input | Edge | abc, 17abc, 17.5, "1 2", 9999999999, empty line, 5000-letter line, -1 | Message each time, program keeps running | "Invalid input. Enter a whole number:" | Pass |
| 52 | Menu out of range and spaces | Edge | 22, then "  20  " | Range message, then the summary runs | "Out of range. Enter a number from 0 to 21: Summary:" | Pass |
| 53 | Couple name checks | Edge | "Ali Hassan", Ali3, empty, 25 letters, sAmI | Messages; saved as "Sami" | "Enter one word only. Try again: Letters only. Try again: Empty input. Try again: Too long (max 20 letters). Try again:" | Pass |
| 54 | Day and guests ranges | Edge | day 0, 366, 365; guests 2001, 1.5, 100 | Messages until valid | "Out of range. Enter a number from 1 to 365:" "Out of range. Enter a number from 1 to 2000: Invalid input. Enter a whole number: Booking 7 added." "Booking 7: Sami | Day 365 | Guests: 100" | Pass |
| 55 | Task ID 0 and a two-word service | Edge | task ID 0, then 1; service "dj set", then DJ | Messages; service saved as "Dj" | "Out of range. Enter a number from 1 to 99999:" "Enter one word only. Try again: Task 1 added." "Task 1 | Booking 7 | Dj | Vendor: Nile | Pending" | Pass |
| 56 | Input ends in the middle of adding | Edge | 1, 500, Sami, then end of file | Safe exit, no endless loop | "Wedding day number (1-365):" "Input ended." "Exiting program. Goodbye!" | Pass |
| 57 | Empty input file | Edge | (empty file) | Safe exit | "Input ended." "Exiting program. Goodbye!" | Pass |

## Messages that cannot be reached from the menu

- "Stack Underflow! Nothing to undo.", "Queue Overflow! The queue is full." and "Queue Underflow! No vendors are waiting." are inside pop, enqueue and dequeue. The menu checks isStackEmpty, isQueueFull and isQueueEmpty before calling them, so these messages never appear.
- "Undo refused: booking X was deleted" and "Undo refused: task X no longer exists" are safety checks. They cannot happen from the menu, because deleting a booking removes its history records and cancelling a task removes the older records of that task (tests 41 and 42).

## Screenshot inputs

`screenshot_inputs/` holds the input of every program screenshot in `Screenshots/`. Each screenshot was taken from a real cmd window running `out\x64\Debug\WeddingPlanning.exe < Tests\screenshot_inputs\<name>.txt` and cropped to the result of the last command.
