#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100
#define MAX_LEN 100
char *filename = "todo.txt";

void addTask() {
    char task[MAX_LEN];
    printf("Enter new task: ");
    getchar(); // clear newline
    fgets(task, MAX_LEN, stdin);
    FILE *fp = fopen(filename, "a");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }
    fprintf(fp, "%s", task);
    fclose(fp);
    printf("Task added!\n");
}

void viewTasks() {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("No tasks found.\n");
        return;
    }
    char task[MAX_LEN];
    int count = 1;
    printf("\n--- To-Do List ---\n");
    while (fgets(task, MAX_LEN, fp)) {
        printf("%d. %s", count++, task);
    }
    fclose(fp);
}

void deleteTask() {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("No tasks to delete.\n");
        return;
    }
    char tasks[MAX_TASKS][MAX_LEN];
    int count = 0;
    while (fgets(tasks[count], MAX_LEN, fp)) {
        count++;
    }
    fclose(fp);

    int del;
    printf("Enter task number to delete: ");
    scanf("%d", &del);
    if (del < 1 || del > count) {
        printf("Invalid task number.\n");
        return;
    }

    fp = fopen(filename, "w");
    for (int i = 0; i < count; i++) {
        if (i != del - 1) {
            fputs(tasks[i], fp);
        }
    }
    fclose(fp);
    printf("Task deleted!\n");
}

int main() {
    int choice;
    do {
        printf("\n1. Add Task\n2. View Tasks\n3. Delete Task\n4. Exit\nChoose: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addTask(); break;
            case 2: viewTasks(); break;
            case 3: deleteTask(); break;
            case 4: printf("Goodbye!\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);
    return 0;
}