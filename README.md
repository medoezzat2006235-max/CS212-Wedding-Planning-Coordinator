# Wedding Planning Coordinator

CS212 - Data Structures, Final Project - Project Idea 91 - Team 91
Misr University for Science and Technology (MUST), College of Information Technology

A console program for the wedding planner at the office desk. It keeps bookings, tasks with their vendors, vendor confirmations and change requests in four data structures and connects them with rules.

| Data Structure | File | Used for |
|---|---|---|
| Binary Search Tree | `bookings.h` | Booking lookup by booking ID (insert, search, update, delete, inorder / preorder / postorder) |
| Singly Linked List | `tasks.h` | Task and vendor records (task ID, booking ID, vendor, service, Pending / Confirmed) |
| Circular Queue (size 5) | `confirmations.h` | Tasks waiting for vendor confirmation (FIFO) |
| Stack (size 5) | `changes.h` | Recent change requests (vendor change, task cancel) with undo (LIFO) |
| Insertion Sort + Binary Search | `sortsearch.h` | Sort tasks by service, find all tasks of a service |

`main.cpp` holds the input functions, the menu (do-while + switch) and the functions that connect the structures.

## Team

Practical section: CRN 7238

| Name | University ID | Responsibility |
|---|---|---|
| Mohamed Ezzat Said (Team Leader) | 200067879 | Testing (`Tests/`, screenshots) |
| Ali Abdelrahim Adel Abdelaal | 200065415 | BST (`bookings.h`) |
| Abdelazeem Mohamed Abdelazeem Heweit | 200079168 | Linked list (`tasks.h`) |
| Mohamed Alaa Ibrahim AbdElHadi | 200079919 | Circular queue (`confirmations.h`) |
| Yassin Ahmed Fahmy | 200067912 | Stack (`changes.h`) |

The menu and integration (`main.cpp`) and sorting and searching (`sortsearch.h`) were written by the whole team.

## Folder

```
Source_Code/              bookings.h, tasks.h, confirmations.h, changes.h, sortsearch.h, main.cpp
Tests/                    testN_<topic>_input.txt, testN_<topic>_output.txt, test_cases.md, screenshot_inputs/
Screenshots/              01-07 program screenshots, parts/ (the single crops), code/ (code images)
Report/                   WeddingPlanning_Team91_Report.docx and .pdf
Individual_Submissions/   one .txt per student
WeddingPlanning.sln / .vcxproj / .vcxproj.filters
```

## Menu

| Group | Options |
|---|---|
| Bookings (BST) | 1 Add, 2 Update, 3 Delete, 4 Search by ID, 5 Show all (traversals) |
| Tasks and Vendors (Linked List) | 6 Add task, 7 Search task by ID, 8 Show all tasks, 9 Show tasks of a booking |
| Vendor Confirmations (Queue) | 10 Confirm next vendor, 11 Show next to confirm, 12 Show confirmation queue |
| Change Requests (Stack) | 13 Change vendor of a task, 14 Cancel a task, 15 Undo last change, 16 Show last change, 17 Show change history |
| Sort and Search | 18 Sort tasks by service, 19 Search tasks by service |
| Other | 20 Summary, 21 Load sample data, 0 Exit |

## Rules

1. A task can only be added for a booking that exists in the BST.
2. A booking that still has tasks cannot be deleted.
3. A task waiting in the confirmation queue cannot be changed or cancelled.
4. A new task is refused when the list is full (10), the booking has 4 tasks, the queue is full (5), the task ID is used, or the booking already has that service.
5. Undo peeks, checks, then pops in both cases. Undo of a cancel is refused when the booking was deleted, the task ID is used again, the booking has 4 tasks, the booking already has that service, the list is full or the queue is full. A restored task is Pending and joins the queue again.
6. An old undo never changes a new item with a reused ID: deleting a booking removes its history records, and cancelling a task removes the older records of that task.
7. When the history is full, the oldest record is dropped with a message.

Input: numbers must be one whole number on the line (spaces around are allowed) and inside the range; names, vendors and services are one word of letters (max 20) saved as `Word`; end of input exits safely.

## Build and run the tests

Open `WeddingPlanning.sln` in Visual Studio (x64, Debug or Release) and build. The exe is created in `out\x64\<Configuration>\`.

Run a test from the project folder in cmd:

```
out\x64\Debug\WeddingPlanning.exe < Tests\test1_bookings_input.txt
```

The saved output of every test is next to its input (`_output.txt`). `Tests/test_cases.md` lists all 57 cases.

## Limitations

- Fixed sizes: stack 5, queue 5, list 10 tasks, 4 tasks per booking; IDs 1-99999.
- When the history is full, the oldest change can no longer be undone.
- Names, vendors and services are one word of letters only.
- The BST is not balanced (IDs added in order make a long chain).
- No files: data is lost when the program ends.
- The wedding day is a number from 1 to 365, not a real date.
- Undo covers vendor changes and cancelled tasks only.
