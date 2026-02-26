//count total number
#include<stdio.h>
#include<stdlib.h>


struct node{
int data;
struct node *next;
};

int countNode(struct node *head){
int count = 0;
struct node *temp = head;

while(temp != NULL){
count++;
temp = temp->next;
}
return count;
}

int main(){
struct node *head ,*second ,*third,*temp;
head = (struct node*)malloc(sizeof(struct node));
second = (struct node*)malloc(sizeof(struct node));
third = (struct node*)malloc(sizeof(struct node));

head->data = 10;
head->next =second;
second->data =20;
second->next = third;

printf("The total node is:%d " , countNode(head));
printf("\n");
return 0;
}
