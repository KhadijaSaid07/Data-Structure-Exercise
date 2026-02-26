#include<stdio.h>
#include<stdlib.h>

struct node{
int data;
struct node *next;
};
int main(){
struct node *head , *second ,*third ,*del ,*temp;
head = (struct node*)malloc(sizeof(struct node));
second = (struct node*)malloc(sizeof(struct node));
third = (struct node*)malloc(sizeof(struct node));

head->data =10;
head->next =second;
second->data =15;
second->next=third;
third->data =20;
third->next = NULL;

temp = head;
while(temp->next->next!=NULL){
temp =temp->next;
}
del =temp->next;
temp->next=NULL;
free(del);
temp = head;
printf("Our deletion at the end is: ");
while(temp != NULL){
printf("%d " ,temp->data);
temp = temp->next;
}
printf("\n");
return 0;
}
