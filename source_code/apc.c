
#include "apc.h"

// Function to insert a new node at the end of the doubly linked list
int insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));

    if (new == NULL)
    {
        return FAILURE;
    }

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    // Handle insertion when the list is empty
    if (*head == NULL)
    {
        *head = new;
        *tail = new;
        return SUCCESS;
    }

    // Link the new node after the current last node
    new->prev = *tail;
    (*tail)->next = new;
    *tail = new;

    return SUCCESS;
}


// Function to insert a new node at the beginning of the doubly linked list
int insert_first(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));

    if (new == NULL)
    {
        return FAILURE;
    }

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    // Handle insertion when the list is empty
    if (*head == NULL)
    {
        *head = new;
        *tail = new;
        return SUCCESS;
    }

    // Link the new node before the current first node
    new->next = *head;
    (*head)->prev = new;
    *head = new;

    return SUCCESS;
}


// Function to display all elements of the doubly linked list
void print_list(node *head)
{
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    // Traverse the list from head to tail and print each digit
    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }

    printf("\n");
}


// Function to convert a string operand into a doubly linked list
void create_list(char *operand, node **head, node **tail,int *decimal_count)
{
    int i = 0;
    int after_decimal = 0;

    *decimal_count = 0;

    // Skip the optional positive or negative sign
    if (operand[i] == '+' || operand[i] == '-')
    {
        i++;
    }

    // Extract digits and maintain the number of decimal places
    while (operand[i] != '\0')
    {
        if (operand[i] == '.')
        {
            after_decimal = 1;
        }
        else
        {
            if (insert_last(head, tail, operand[i] - '0') == FAILURE)
            {
                delete_list(head, tail);
                printf("Memory allocation failed\n");
                return;
            }

            if (after_decimal)
            {
                (*decimal_count)++;
            }
        }

        i++;
    }
}


// Function to delete all nodes and release the allocated memory
int delete_list(node **head, node **tail)
{
    if (*head == NULL)
    {
        return FAILURE;
    }

    node *temp = *head;

    // Traverse the list and free each allocated node
    while (temp != NULL)
    {
        node *next = temp->next;
        free(temp);
        temp = next;
    }

    *head = NULL;
    *tail = NULL;

    return SUCCESS;
}


// Function to remove unnecessary leading zeros from the list
void remove_pre_zeros(node **head)
{
    // Continue deleting leading zeros while at least one digit remains
    while (*head != NULL && (*head)->data == 0 && (*head)->next != NULL)
    {
        node *temp = *head;

        *head = (*head)->next;
        (*head)->prev = NULL;

        free(temp);
    }
}


// Function to calculate the number of nodes in the linked list
int list_len(node *head)
{
    int count = 0;

    // Traverse the list and count the nodes
    while (head != NULL)
    {
        count++;
        head = head->next;
    }

    return count;
}


// Function to compare two numbers stored in doubly linked lists
int compare_list(node *head1, node *head2)
{
    int len1 = list_len(head1);
    int len2 = list_len(head2);

    // Compare the number of digits first
    if (len1 > len2)
    {
        return OPERAND1;
    }

    if (len1 < len2)
    {
        return OPERAND2;
    }

    // Compare corresponding digits when both numbers have equal length
    while (head1 != NULL && head2 != NULL)
    {
        if (head1->data > head2->data)
        {
            return OPERAND1;
        }

        if (head1->data < head2->data)
        {
            return OPERAND2;
        }

        head1 = head1->next;
        head2 = head2->next;
    }

    return SAME;
}


// Function to validate whether the given operand contains valid numeric characters
int validate_operand(char *str)
{
    int i = 0;
    int digit_count = 0;
    int dot_count = 0;

    // Skip the optional sign
    if (str[i] == '+' || str[i] == '-')
    {
        i++;
    }

    // Check each character for digits or a valid decimal point
    for (; str[i] != '\0'; i++)
    {
        if (str[i] >= '0' && str[i] <= '9')
        {
            digit_count++;
        }
        else if (str[i] == '.')
        {
            dot_count++;

            if (dot_count > 1)
            {
                return FAILURE;
            }
        }
        else
        {
            return FAILURE;
        }
    }

    // At least one digit must be present
    if (digit_count == 0)
    {
        return FAILURE;
    }

    return SUCCESS;
}


// Function to validate command-line arguments and supported operations
int cla_validation(int argc, char *argv[])
{
    // Validate the first operand
    if (argc < 2 || validate_operand(argv[1]) == FAILURE)
    {
        printf("Error: Invalid first operand\n");
        return FAILURE;
    }

    // Check factorial operation separately because it requires one operand
    if (argc == 3 && strcmp(argv[2], "!") == 0)
    {
        if (argv[1][0] == '-' || strchr(argv[1], '.') != NULL)
        {
            printf("Error: Factorial accepts only non-negative integers\n");
            return FAILURE;
        }

        return SUCCESS;
    }

    // Validate the number of arguments for normal arithmetic operations
    if (argc != 4)
    {
        printf("Error: Invalid number of arguments\n");
        return FAILURE;
    }

    // Check whether the given operator is supported
    if (strcmp(argv[2], "+") != 0 &&
        strcmp(argv[2], "-") != 0 &&
        strcmp(argv[2], "x") != 0 &&
        strcmp(argv[2], "X") != 0 &&
        strcmp(argv[2], "*") != 0 &&
        strcmp(argv[2], "/") != 0 &&
        strcmp(argv[2], "%") != 0)
    {
        printf("Invalid operator!\n");
        display_operators();
        return FAILURE;
    }

    // Validate the second operand
    if (validate_operand(argv[3]) == FAILURE)
    {
        printf("Error: Invalid second operand\n");
        return FAILURE;
    }

    return SUCCESS;
}


// Function to display the calculator menu and available operations
void display_menu(void)
{
    printf("\n");
    printf("====================================\n");
    printf("   ARBITRARY PRECISION CALCULATOR\n");
    printf("====================================\n");
    printf("Supported Operations:\n");
    printf("+       : Addition\n");
    printf("-       : Subtraction\n");
    printf("x, X, * : Multiplication\n");
    printf("/       : Division\n");
    printf("%%       : Modulus\n");
    printf("!       : Factorial\n");
    printf("------------------------------------\n");
    printf("Usage: ./a.out operand1 operator operand2\n");
    printf("Example: ./a.out 123 + 456\n");
    printf("Factorial: ./a.out 5 !\n");
    printf("====================================\n\n");
}


// Function to display the supported arithmetic operators
void display_operators(void)
{
    printf("Supported operators:\n");
    printf("+  : Addition\n");
    printf("-  : Subtraction\n");
    printf("x  : Multiplication\n");
    printf("X  : Multiplication\n");
    printf("*  : Multiplication\n");
    printf("/  : Division\n");
    printf("%% : Modulus\n");
}


// Function to append zeros to the end of a linked list for decimal alignment
int align_decimal(node **head, node **tail, int count)
{
    // Append the required number of zeros
    while (count > 0)
    {
        if (insert_last(head, tail, 0) == FAILURE)
        {
            return FAILURE;
        }

        count--;
    }

    return SUCCESS;
}


// Function to display a linked-list result with decimal point and sign
void print_decimal_result(node *head,node *tail, int decimal_count, int sign)
{
    // Remove and free trailing zeros after the decimal point
    while (decimal_count > 0 && tail->data == 0)
    {
        node *temp = tail;

        tail = tail->prev;

        if (tail != NULL)
        {
            tail->next = NULL;
        }

        free(temp);
        decimal_count--;
    }
    
    int len = list_len(head);
    int position = len - decimal_count;
    int i = 0;

    // Display the negative sign only for non-zero results
    if (sign == -1 && !(len == 1 && head->data == 0))
    {
        printf("-");
    }

    // Print the result directly when there are no decimal places
    if (decimal_count == 0)
    {
        while (head != NULL)
        {
            printf("%d", head->data);
            head = head->next;
        }

        printf("\n");
        return;
    }

    // Handle results where leading zeros are required after the decimal point
    if (position <= 0)
    {
        printf("0.");

        for (i = 0; i < -position; i++)
        {
            printf("0");
        }

        i = 0;
    }

    // Print digits and insert the decimal point at the correct position
    while (head != NULL)
    {
        if (position > 0 && i == position)
        {
            printf(".");
        }

        printf("%d", head->data);
        head = head->next;
        i++;
    }

    printf("\n");
}


// Function to append zeros at the end of a linked list
int append_zeros(node **head, node **tail, int count)
{
    // Insert the required number of zeros
    while (count > 0)
    {
        if (insert_last(head, tail, 0) == FAILURE)
        {
            return FAILURE;
        }

        count--;
    }

    return SUCCESS;
}