#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Node for Linked List (History Recording Module)
typedef struct ImageNode {
    char name[50];
    char path[100];
    char timestamp[50];
    struct ImageNode* next;
} ImageNode;

ImageNode* head = NULL; // Linked List head

// Stack for Recently Viewed Images (Recent Images Module)
#define MAX 100
char stack[MAX][50];
int top = -1;

// Function to get current time (History Recording Module)
void getTime(char* buffer) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, 50, "%Y-%m-%d %H:%M:%S", t);
}

// Add image to history (History Management Module)
void addImage(char* name, char* path) {
    ImageNode* newNode = (ImageNode*)malloc(sizeof(ImageNode));
    strcpy(newNode->name, name);
    strcpy(newNode->path, path);
    getTime(newNode->timestamp);
    newNode->next = head;
    head = newNode;
    printf("Added: %s at %s\n", name, newNode->timestamp);
}

// View history (History Management Module)
void viewHistory() {
    ImageNode* current = head;
    if (!current) {
        printf("No history available.\n");
        return;
    }
    printf("\n--- Image History ---\n");
    while (current) {
        printf("Name: %s | Path: %s | Time: %s\n",
               current->name, current->path, current->timestamp);
        current = current->next;
    }
}

// Delete specific image (Delete/Clear History Module)
void deleteImage(char* name) {
    ImageNode* current = head;
    ImageNode* prev = NULL;
    while (current) {
        if (strcmp(current->name, name) == 0) {
            if (prev) prev->next = current->next;
            else head = current->next;
            free(current);
            printf("Deleted: %s\n", name);
            return;
        }
        prev = current;
        current = current->next;
    }
    printf("%s not found in history.\n", name);
}

// Clear history (Delete/Clear History Module)
void clearHistory() {
    ImageNode* current = head;
    while (current) {
        ImageNode* temp = current;
        current = current->next;
        free(temp);
    }
    head = NULL;
    printf("History cleared.\n");
}

// Stack Operations (Recent Images Module)
void viewImage(char* name) {
    if (top < MAX - 1) {
        strcpy(stack[++top], name);
        printf("Viewing: %s\n", name);
    } else {
        printf("Stack overflow!\n");
    }
}

void recentImage() {
    if (top >= 0) {
        printf("Most recent: %s\n", stack[top]);
    } else {
        printf("No recent images.\n");
    }
}

void backImage() {
    if (top >= 0) {
        printf("Back to: %s\n", stack[top--]);
    } else {
        printf("No images to go back.\n");
    }
}

// Image Viewing Module (simulated)
void displayImage(char* name, char* path) {
    printf("Displaying image: %s from %s\n", name, path);
}

// Storage Module (File Handling)
void saveHistoryToFile() {
    FILE *fp = fopen("history.txt", "w");
    ImageNode* current = head;
    while(current) {
        fprintf(fp, "%s %s %s\n", current->name, current->path, current->timestamp);
        current = current->next;
    }
    fclose(fp);
    printf("History saved to file.\n");
}

void loadHistoryFromFile() {
    FILE *fp = fopen("history.txt", "r");
    if(!fp) return;
    char name[50], path[100], timestamp[50];
    while(fscanf(fp, "%s %s %s", name, path, timestamp) != EOF) {
        addImage(name, path); // timestamp regenerated
    }
    fclose(fp);
    printf("History loaded from file.\n");
}

// User Interface Module (Menu-driven)
void userInterface() {
    int choice;
    char name[50], path[100];
    do {
        printf("\n--- Image Viewer Menu ---\n");
        printf("1. Open Image\n2. View History\n3. Delete Image\n4. Clear History\n");
        printf("5. Recent Image\n6. Back\n7. Save History\n8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter image name: ");
                scanf("%s", name);
                printf("Enter image path: ");
                scanf("%s", path);
                addImage(name, path);
                viewImage(name);
                displayImage(name, path);
                break;
            case 2: viewHistory(); break;
            case 3:
                printf("Enter image name to delete: ");
                scanf("%s", name);
                deleteImage(name);
                break;
            case 4: clearHistory(); break;
            case 5: recentImage(); break;
            case 6: backImage(); break;
            case 7: saveHistoryToFile(); break;
            case 8: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 8);
}

// Main Function
int main() {
    loadHistoryFromFile();   // Load saved history at start
    userInterface();         // Run menu-driven interface
    saveHistoryToFile();     // Save history before exit
    return 0;
}