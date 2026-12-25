# Reading Progress Tracker (`26011CSEAI0109_project_assignment.c`)

A menu-driven C program to track reading progress across books and articles using page counts, calculate completion percentages, and summarize total pages read across all items.

## Line-by-Line Code Explanation

### Headers & Macros
- `#include <stdio.h>` — Brings in standard input/output functions (`printf`, `scanf`). Needed to show menus and read user input.
- `#include <string.h>` — Included for string utilities (not actively called in the final snippet, though useful if you later add `strcmp` or `strcpy`).
- `#define MAX_ITEMS 50` — Sets a constant array size of 50. Avoids "magic numbers" so you can change the capacity in one place.

### Struct Definition
- `struct ReadingItem {` — Starts the custom data structure required by the spec (`ReadingItem`).
- `char title[50];` — Stores the book or article name (up to 49 characters + null terminator).
- `char type[15];` — Stores `"Book"` or `"Article"` as text.
- `int totalPages;` — Total page count for percentage and completion checks.
- `int pagesRead;` — Tracks current reading progress.
- `};` — Ends the struct definition.

### `main()` & State Variables
- `int main() {` — Program entry point.
- `struct ReadingItem items[MAX_ITEMS];` — Array holding up to 50 reading items in memory.
- `int count = 0;` — Tracks how many items have actually been added so far.
- `int choice;` — Stores the user's menu selection.
- `while (1) {` — Infinite loop so the tracker keeps running until the user chooses Exit.

### Menu Display & Input
- `printf("\n--- Reading Progress Tracker ---\n");` through `printf("Enter your choice: ");` — Prints a simple text UI for the four actions.
- `scanf("%d", &choice);` — Reads the integer menu option.

### Option 1: Add Reading Item
- `if (choice == 1) {` — Handles adding a new item.
- `if (count >= MAX_ITEMS) { ... continue; }` — Prevents writing past the end of `items[]` (buffer overflow).
- `scanf(" %49[^\n]", items[count].title);` — Reads a full title including spaces, while `%49` prevents overflow. Leading space skips leftover newlines.
- `scanf(" %14s", items[count].type);` — Reads a single-word type (`Book` or `Article`) safely.
- `scanf("%d", &items[count].totalPages);` — Reads total pages.
- `if (items[count].totalPages <= 0) { ... continue; }` — Rejects zero or negative page counts so later division by `totalPages` can never divide by zero.
- `items[count].pagesRead = 0;` — Initializes progress cleanly at `0`.
- `count++;` — Advances the item counter.
- `printf("Item added successfully!\n");` — Confirms addition.

### Option 2: Update Pages Read
- `} else if (choice == 2) {` — Handles updating `pagesRead`.
- `if (count == 0) { ... continue; }` — Stops early if there is nothing to update.
- `for (int i = 0; i < count; i++) { printf(...); }` — Lists items with 1-based numbers so the user can pick one easily.
- `int index, newPages;` — Variables for the chosen item and updated page count.
- `scanf("%d", &index); index--;` — Converts 1-based display numbering to 0-based C array indexing.
- `if (index < 0 || index >= count) { ... continue; }` — Guards against out-of-range selections.
- `scanf("%d", &newPages);` — Reads the new `pagesRead` value.
- `if (newPages < 0) { ... }` — Enforces the lower-bound rule (`pagesRead >= 0`).
- `} else if (newPages > items[index].totalPages) { ... }` — Enforces the upper-bound rule (`pagesRead <= totalPages`).
- `} else { items[index].pagesRead = newPages; ... }` — Saves the validated update.

### Option 3: View Progress & Summary
- `} else if (choice == 3) {` — Displays per-item progress and the overall total.
- `if (count == 0) { ... continue; }` — Handles an empty list gracefully.
- `int totalPagesReadAll = 0;` — Accumulator for the cross-item sum requirement.
- `for (int i = 0; i < count; i++) {` — Loops through every stored item.
- `float percent = ((float)items[i].pagesRead / items[i].totalPages) * 100;` — Casts to `float` so C performs floating-point division instead of truncating to `0`.
- `totalPagesReadAll += items[i].pagesRead;` — Adds this item's pages to the grand total.
- `printf("%d. [%s] %s - %d/%d pages (%.1f%%)", ...);` — Prints formatted details with one decimal place.
- `if (items[i].pagesRead == items[i].totalPages) { printf(" [COMPLETED]"); }` — Implements the exact completion check from the prompt.
- `printf("\nTotal pages read across all items: %d\n", totalPagesReadAll);` — Prints the aggregate total after the loop.

### Option 4, Invalid Input & Return
- `} else if (choice == 4) { printf("Goodbye!\n"); break; }` — Exits the `while (1)` loop cleanly.
- `} else { printf("Invalid choice. Please try again.\n"); }` — Catches menu numbers outside `1`–`4`.
- `return 0;` — Signals normal program termination to the operating system.
