#include<stdio.h>
#include<stdlib.h>

struct node{
int data;
struct node *next;
};
int main(){
struct node *head ,*second ,*third,*temp ,*del;
head = (struct node*)malloc(sizeof(struct node));
second = (struct node*)malloc(sizeof(struct node));
third = (struct node*)malloc(sizeof(struct node));

head->data =10;
head->next =second;
second->data =20;
second->next = third;
third->data =30;

temp = head;
int pos =1;

for(int i= 0;i<pos;i++){
temp=temp->next;
}

del=temp->next;
temp->next = del->next;
free(del);


temp =head;
printf("Our deletion at end is: ");
while(temp != NULL){
printf("%d " ,temp->data);
temp = temp->next;
}
printf("\n");
return 0;
}
