#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *head = NULL;

// Insert at Beginning
void insert_begin() {
    struct node *nw;
    int value;

    printf("Enter value: ");
    scanf("%d", &value);

    nw = (struct node*)malloc(sizeof(struct node));
    nw->data = value;
    nw->next = head;
    head = nw;

    printf("Inserted at beginning.\n");
}

// Insert at End
void insert_end() {
    struct node *nw, *temp;
    int value;

    printf("Enter value: ");
    scanf("%d", &value);

    nw = (struct node*)malloc(sizeof(struct node));
    nw->data = value;
    nw->next = NULL;

    if (head == NULL) {
        head = nw;
    } else {
        temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = nw;
    }

    printf("Inserted at end.\n");
}

// Insert at Position
void insert_position() {
    struct node *nw, *temp;
    int value, pos, i;

    printf("Enter value: ");
    scanf("%d", &value);

    printf("Enter position (starting from 0): ");
    scanf("%d", &pos);

    nw = (struct node*)malloc(sizeof(struct node));
    nw->data = value;

    if (pos == 0) {
        nw->next = head;
        head = nw;
        return;
    }

    temp = head;
    for (i = 0; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL) {
        printf("Invalid position!\n");
        free(nw);
        return;
    }

    nw->next = temp->next;
    temp->next = nw;

    printf("Inserted at position %d.\n", pos);
}

// Delete from Beginning
void delete_begin() {
    struct node *temp;

    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    temp = head;
    head = head->next;
    free(temp);

    printf("Deleted from beginning.\n");
}

// Display List
void display() {
    struct node *temp = head;

    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    printf("Linked List: ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n--- MENU ---\n");
        printf("1. Insert at Beginning\n");
        printf("2. Insert at End\n");
        printf("3. Insert at Position\n");
        printf("4. Delete from Beginning\n");
        printf("5. Display\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: insert_begin(); break;
            case 2: insert_end(); break;
            case 3: insert_position(); break;
            case 4: delete_begin(); break;
            case 5: display(); break;
            case 6: exit(0);
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}
