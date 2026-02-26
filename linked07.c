#include<stdio.h>
#include<stdlib.h>

struct node{
int data;
struct node *next;
};
int main(){
struct node *head ,*second ,*third ,*nw ,*temp;

head = (struct node*)malloc(sizeof(struct node));
second = (struct node*)malloc(sizeof(struct node));
third = (struct node*)malloc(sizeof(struct node));

head->data = 10;
head->next =second;
second->data = 20;
second->next = third;
third->data = 30;
third->next = NULL;

nw = (struct node*)malloc(sizeof(struct node));
nw->data = 50;
nw->next = NULL;

temp = head;
while(temp->next != NULL){
temp = temp->next;
}
temp->next =nw;

temp = head;
printf("Our insertion at the end is: ");
while(temp!=NULL){
printf("%d " ,temp->data);
temp = temp->next;
}
printf("\n");
return 0;
}
