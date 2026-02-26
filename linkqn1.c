#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

int countNodes(struct node *head) {
    int count = 0;
    struct node *temp = head;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }

    return count;
}

int main() {
    struct node *head = NULL, *nw, *temp;
    int n, value, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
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
    }

    printf("Total nodes = %d\n", countNodes(head));

    return 0;
}

