#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SUCCESS 1
#define FAILURE 0
#define SAME 0
#define OPERAND1 1
#define OPERAND2 2


/* Node structure for doubly linked list */
typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
}node;


/* Adds two large numbers */
void addition(node *tail1, node *tail2, node **headR, node **tailR);

/* Subtracts two large numbers */
void subtraction(node *tail1, node *tail2, node **headR, node **tailR);

/* Multiplies two large numbers */
void multiplication(node *tail1, node *tail2, node **headR, node **tailR);

/* Divides two large numbers */
void division(node *head1, node *head2, node **headR, node **tailR);


/* Converts operand string to linked list */
void create_list(char *opr, node **head, node **tail);


/* Inserts node at beginning */
int insert_first(node **head, node **tail, int data);

/* Inserts node at end */
int insert_last(node **head, node **tail, int data);

/* Deletes entire linked list */
int delete_list(node **head, node **tail);

/* Prints linked list */
void print_list(node *head);

/* Compares two operand lists */
int compare_list(node *head1, node *head2);

/* Returns length of list */
int list_len(node *head);

/* Removes leading zeros */
void remove_pre_zeros(node **head);

#endif