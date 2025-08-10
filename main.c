#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/input_utils.h"


typedef struct Task {
    char name[50];
    struct Task* next;
} Task;

Task* taskQueue = NULL; // FIFO
Task* undoStack = NULL; // LIFO

void enqueue(char* taskName);
void dequeue();
void pushUndo(char* taskName);
void undoLast();
void showTasks();

int main() {
    int choice;
    char task[50];

    do {
        printf("\n1. Add Task\n2. View Tasks\n3. Complete Task\n4. Undo Last Add\n5. Exit\nChoice: ");
        scanf("%d", &choice);
        getchar(); // consume newline
 
        switch (choice) {
            case 1:
                printf("Enter Task: ");
                fgets(task, sizeof(task), stdin);
                task[strcspn(task, "\n")] = 0;
                enqueue(task);
                pushUndo(task);
                break;
            case 2:
                showTasks();
                break;
            case 3:
                dequeue();
                break;
            case 4:
                undoLast();
                break;
            case 5:
                printf("Exiting...\n");
                break;
        }
    } while (choice != 5);

    return 0;
}

void enqueue(char* taskName) {
    Task* newTask = malloc(sizeof(Task));
    if (!newTask) {
        printf("Memory allocation failed.\n");
        return;
    }
    strcpy(newTask->name, taskName);
    newTask->next = NULL;

    if (taskQueue == NULL) {
        taskQueue = newTask;
    } else {
        Task* temp = taskQueue;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newTask;
    }

    printf("Task '%s' added to queue.\n", taskName);
}

void dequeue() {
    if (taskQueue == NULL) {
        printf("No tasks to complete.\n");
        return;
    }

    Task* temp = taskQueue;
    printf("Completed task: %s\n", temp->name);
    taskQueue = taskQueue->next;
    free(temp);
}

void pushUndo(char* taskName) {
    Task* newUndo = malloc(sizeof(Task));
    if (!newUndo) {
        printf("Memory allocation failed.\n");
        return;
    }
    strcpy(newUndo->name, taskName);
    newUndo->next = undoStack;
    undoStack = newUndo;
}

void undoLast() {
    if (undoStack == NULL) {
        printf("Nothing to undo.\n");
        return;
    }

    char undoneTask[50];
    strcpy(undoneTask, undoStack->name);

    // Remove from undo stack
    Task* tempUndo = undoStack;
    undoStack = undoStack->next;
    free(tempUndo);

    // Remove from queue tail (since we only allow undo of last-added)
    if (taskQueue == NULL) return;

    Task* current = taskQueue;
    Task* prev = NULL;

    while (current->next != NULL) {
        prev = current;
        current = current->next;
    }

    if (prev == NULL) {
        // Only one node in queue
        taskQueue = NULL;
    } else {
        prev->next = NULL;
    }

    free(current);

    printf("Undone task: %s\n", undoneTask);
}

void showTasks() {
    if (taskQueue == NULL) {
        printf("No tasks in the queue.\n");
        return;
    }

    printf("Current Tasks:\n");
    Task* temp = taskQueue;
    int i = 1;
    while (temp != NULL) {
        printf("%d. %s\n", i++, temp->name);
        temp = temp->next;
    }
}