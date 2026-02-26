#include<stdio.h>
#include<stdlib.h>

struct node{
int data;
struct node *next;
};

int main(){
struct node *head ,*second ,*third ,*nw , *temp;
head = (struct node*)malloc(sizeof(struct node));
second = (struct node*)malloc(sizeof(struct node));
third= (struct node*)malloc(sizeof(struct node));

head->data =10;
head->next =second;
second->data =20;
second->next = third;
third->data =30;
third->next =NULL;

nw = (struct node*)malloc(sizeof(struct node));
nw->data = 100;

temp =head;
int pos = 1;
for (int i = 0; i<pos;i++){
temp = temp->next;
}

nw->next=temp->next;
temp->next = nw;

temp = head;
printf("Our insertion at the middle is: ");
while(temp != NULL){
printf("%d " , temp->data);
temp = temp->next;
}
printf("\n");
return 0;
}
