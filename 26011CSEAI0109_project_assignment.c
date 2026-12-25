#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 50

struct ReadingItem {
    char title[50];
    char type[15];
    int totalPages;
    int pagesRead;
};

int main() {
    struct ReadingItem items[MAX_ITEMS];
    int count = 0;
    int choice;

    while (1) {
        printf("\n--- Reading Progress Tracker ---\n");
        printf("1. Add Reading Item\n");
        printf("2. Update Pages Read\n");
        printf("3. View Progress & Summary\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            if (count >= MAX_ITEMS) {
                printf("List is full!\n");
                continue;
            }

            printf("Enter title: ");
            scanf(" %49[^\n]", items[count].title);

            printf("Enter type (Book/Article): ");
            scanf(" %14s", items[count].type);

            printf("Enter total pages: ");
            scanf("%d", &items[count].totalPages);

            if (items[count].totalPages <= 0) {
                printf("Error: Total pages must be greater than 0.\n");
                continue;
            }

            items[count].pagesRead = 0;
            count++;
            printf("Item added successfully!\n");

        } 
        else if (choice == 2) {
            if (count == 0) {
                printf("No items available to update.\n");
                continue;
            }

            printf("\nSelect an item to update:\n");
            for (int i = 0; i < count; i++) {
                printf("%d. %s (%d/%d pages)\n", i + 1, items[i].title, items[i].pagesRead, items[i].totalPages);
            }

            int index, newPages;
            printf("Enter item number: ");
            scanf("%d", &index);
            index--;

            if (index < 0 || index >= count) {
                printf("Invalid item number!\n");
                continue;
            }

            printf("Enter updated pages read: ");
            scanf("%d", &newPages);

            if (newPages < 0) {
                printf("Error: Pages read cannot be less than 0.\n");
            } else if (newPages > items[index].totalPages) {
                printf("Error: Pages read cannot exceed total pages (%d).\n", items[index].totalPages);
            } else {
                items[index].pagesRead = newPages;
                printf("Progress updated!\n");
            }

        } 
        else if (choice == 3) {
            if (count == 0) {
                printf("No reading items added yet.\n");
                continue;
            }

            int totalPagesReadAll = 0;
            printf("\n--- Reading Progress ---\n");

            for (int i = 0; i < count; i++) {
                float percent = ((float)items[i].pagesRead / items[i].totalPages) * 100;
                totalPagesReadAll += items[i].pagesRead;

                printf("%d. [%s] %s - %d/%d pages (%.1f%%)",
                       i + 1, items[i].type, items[i].title,
                       items[i].pagesRead, items[i].totalPages, percent);

                if (items[i].pagesRead == items[i].totalPages) {
                    printf(" [COMPLETED]");
                }
                printf("\n");
            }

            printf("\nTotal pages read across all items: %d\n", totalPagesReadAll);

        } 
        else if (choice == 4) {
            printf("Goodbye!\n");
            break;

        }
        else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
