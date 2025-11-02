#include <stdio.h>

void push(int stack[], int *top, int maxSize);
void pop(int stack[], int *top);
void show(int stack[], int top);
void display(int stack[], int top);

int main() {
    int stack[100];
    int top = -1;
    int maxSize;
    int choice;

    printf("-----------------------------\n");
    printf("STACK IMPLEMENTATION PROGRAM\n");
    printf("-----------------------------\n");

    printf("Enter maximum size of stack: ");
    scanf("%d", &maxSize);

    while (1) {
        printf("\nMenu:\n");
        printf("1. PUSH\n");
        printf("2. POP\n");
        printf("3. TOP ELEMENT\n");
        printf("4. DISPLAY\n");
        printf("5. EXIT\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                push(stack, &top, maxSize);
                break;
            case 2:
                pop(stack, &top);
                break;
            case 3:
                show(stack, top);
                break;
            case 4:
                display(stack, top);
                break;
            case 5:
                printf("Exiting program... Thank you!\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void push(int stack[], int *top, int maxSize) {
    if (*top == maxSize - 1) {
        printf("Stack Overflow! Cannot push more items.\n");
    } else {
        int value;
        printf("Enter value to push: ");
        scanf("%d", &value);
        (*top)++;
        stack[*top] = value;
        printf("%d pushed successfully.\n", value);
    }
}

void pop(int stack[], int *top) {
    if (*top == -1) {
        printf("Stack Underflow! No elements to pop.\n");
    } else {
        printf("%d popped successfully.\n", stack[*top]);
        (*top)--;
    }
}

void show(int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty.\n");
    } else {
        printf("Top element is: %d\n", stack[top]);
    }
}

void display(int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty.\n");
    } else {
        printf("Current Stack Elements:\n");
        for (int i = top; i >= 0; i--) {
            printf("%d\n", stack[i]);
        }
    }
}
