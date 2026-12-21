
#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function return status.
#define SUCCESS     1
#define FAILURE     0

// Comparison results for two operands.
#define SAME        0
#define OPERAND1    1
#define OPERAND2    2

// Doubly linked list node structure.
typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
} node;

// Arithmetic operation functions.
int addition(node *head1, node *tail1,node *head2, node *tail2,int sign1, int sign2,node **headR, node **tailR);

int subtraction(node *tail1, node *tail2,node **headR, node **tailR);

int multiplication(node *tail1, node *tail2, node **headR, node **tailR);

int division(node *head1, node *tail1, node *head2, node *tail2, int decimal1, int decimal2, char oper, node **headQ, node **tailQ,  node **headRem, node **tailRem);

// Factorial operation.
int factorial(int n, node **headR, node **tailR);

// Command-line argument validation.
int cla_validation(int argc, char *argv[]);
int validate_operand(char *str);

// Linked list operations.
void create_list(char *opr, node **head, node **tail, int *decimal_count);

int insert_first(node **head, node **tail, int data);
int insert_last(node **head, node **tail, int data);
int delete_list(node **head, node **tail);
void print_list(node *head);

// Linked list utility functions.
int compare_list(node *head1, node *head2);
int list_len(node *head);
void remove_pre_zeros(node **head);

// Decimal handling functions.
int align_decimal(node **head, node **tail, int count);
int append_zeros(node **head, node **tail, int count);
void print_decimal_result(node *head,node *tailQ, int decimal_count, int sign);

// Display functions.
void display_operators(void);
void display_menu(void);

#endif
