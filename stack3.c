#include <stdio.h>
#include <stdlib.h>
#define SIZE 5  // Small size for learning

int stack[SIZE];
int top = -1;   // Empty stack

// Check if stack is empty
int isEmpty() {
    return top == -1;
}

// Check if stack is full
int isFull() {
    return top == SIZE - 1;
}

// Add element to stack
void push(int value) {
    if (isFull()) {
        printf("Stack Overflow! Cannot push %d\n", value);
        return;
    }
    top++;
    stack[top] = value;
    printf("Pushed: %d\n", value);
}

// Remove element from stack
int pop() {
    if (isEmpty()) {
        printf("Stack Underflow! No element to pop\n");
        return -1;
    }
    int value = stack[top];
    top--;
    printf("Popped: %d\n", value);
    return value;
}

// Look at top element without removing
int peek() {
    if (isEmpty()) {
        printf("Stack is empty\n");
        return -1;
    }
    return stack[top];
}

// Display all elements
void display() {
    if (isEmpty()) {
        printf("Stack is empty\n");
        return;
    }
    
    printf("\nStack (top to bottom):\n");
    printf("TOP -> ");
    for (int i = top; i >= 0; i--) {
        printf("%d ", stack[i]);
        if (i > 0) printf("| ");
    }
    printf("\n");
    printf("Stack size: %d/%d\n", top + 1, SIZE);
}

int main() {
    int choice, value;
    
    printf("=== SIMPLE STACK DEMO ===\n");
    printf("Stack size: %d\n\n", SIZE);
    
    do {
        printf("\n--- MENU ---\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Check Empty/Full\n");
        printf("6. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                printf("Enter value to push: ");
                scanf("%d", &value);
                push(value);
                display();
                break;
                
            case 2:
                value = pop();
                if (value != -1)
                    printf("Removed: %d\n", value);
                display();
                break;
                
            case 3:
                value = peek();
                if (value != -1)
                    printf("Top element: %d\n", value);
                break;
                
            case 4:
                display();
                break;
                
            case 5:
                printf("Empty? %s\n", isEmpty() ? "Yes" : "No");
                printf("Full? %s\n", isFull() ? "Yes" : "No");
                printf("Elements: %d/%d\n", top + 1, SIZE);
                break;
                
            case 6:
                printf("Goodbye!\n");
                break;
                
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 6);
    
    return 0;
}
