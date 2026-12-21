/*
 * PROJECT DESCRIPTION:
 *
 * The Arbitrary Precision Calculator (APC) is implemented using C
 * programming and Doubly Linked Lists. It performs arithmetic
 * operations on large numbers beyond the range of standard C data
 * types. Each digit is stored in a separate node containing previous
 * and next pointers. The calculator supports addition, subtraction,
 * multiplication, division, modulus and factorial operations,
 * including positive, negative and decimal numbers.
 *
 * INPUT VALIDATION AND LIST CREATION:
 *
 * The program accepts operands and operators through command-line
 * arguments. The cla_validation() function validates the command-line
 * arguments, while validate_operand() checks the operand format.
 * The create_list() function converts the operands into Doubly Linked
 * Lists and maintains the decimal count separately.
 *
 * LINKED LIST FUNCTIONS:
 *
 * The insert_first() and insert_last() functions insert digits into
 * the linked lists. The delete_list() function frees dynamically
 * allocated memory. The compare_list() function compares two
 * operands, list_len() calculates the number of nodes, and
 * remove_pre_zeros() removes unnecessary leading zeros.
 *
 * ARITHMETIC OPERATIONS:
 *
 * The addition() function performs digit-wise addition using carry
 * and handles different signs with the help of compare_list() and
 * subtraction(). The subtraction() function performs digit-wise
 * subtraction using borrow. The multiplication() function generates
 * partial products and combines them using addition().
 *
 * The division() function performs division using repeated
 * subtraction and calculates both quotient and remainder.
 * The factorial() function calculates factorial by repeatedly
 * performing multiplication.
 *
 * DECIMAL HANDLING AND RESULT DISPLAY:
 *
 * The align_decimal() and append_zeros() functions adjust decimal
 * positions during arithmetic operations. The print_decimal_result()
 * function displays the result with the appropriate decimal position
 * and sign. The print_list() function displays linked-list data.
 *
 * PROGRAM FLOW:
 *
 * After validation, the operands are converted into linked lists.
 * Based on the operator, the corresponding arithmetic function is
 * called. The calculated result is displayed, and temporary linked
 * lists are released using delete_list() to manage memory.
 
Expected Output:

====================================
   ARBITRARY PRECISION CALCULATOR
====================================
Supported Operations:
+       : Addition
-       : Subtraction
x, X, * : Multiplication
/       : Division
%       : Modulus
!       : Factorial
------------------------------------
Usage: ./apc.exe operand1 operator operand2
Example: ./apc.exe 123 + 456
====================================

Input:
./apc.exe 123 + 456

Expected Output:
Result: 579
 

Input:
./apc.exe 10 / 3

Expected Output:
Result: 3.3333
 
 */




#include "apc.h"

// Main function to perform arithmetic operations using command-line arguments
int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL;
    node *head2 = NULL, *tail2 = NULL;
    node *headR = NULL, *tailR = NULL;
    node *headQ = NULL, *tailQ = NULL;
    node *headRem = NULL, *tailRem = NULL;

    int sign1 = 1, sign2 = 1, result;
    int decimal1 = 0, decimal2 = 0;

    // Display help menu when requested
    if (argc == 2 && strcmp(argv[1], "--help") == 0)
    {
        display_menu();
        return SUCCESS;
    }

    // Validate command-line arguments
    if (cla_validation(argc, argv) == FAILURE)
    {
        return FAILURE;
    }

    // Handle factorial operation separately because it requires only one operand
    if (strcmp(argv[2], "!") == 0)
    {
        int n = atoi(argv[1]);

        if (factorial(n, &headR, &tailR) == SUCCESS)
        {
            printf("Result: ");
            print_list(headR);
        }
        else
        {
            printf("Factorial calculation failed\n");
        }

        delete_list(&headR, &tailR);
        return SUCCESS;
    }

    // Determine the signs of both operands
    if (argv[1][0] == '-')
    {
        sign1 = -1;
    }
    else if (argv[1][0] == '+')
    {
        sign1 = 1;
    }

    if (argv[3][0] == '-')
    {
        sign2 = -1;
    }
    else if (argv[3][0] == '+')
    {
        sign2 = 1;
    }

    // Convert both operands into doubly linked lists
    create_list(argv[1], &head1, &tail1, &decimal1);
    create_list(argv[3], &head2, &tail2, &decimal2);

    // Remove unnecessary leading zeros from both operands
    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    char oper = argv[2][0];

    // Perform the requested arithmetic operation
    switch (oper)
    {
        case '+':
        case '-':
        {
            int max_decimal;

            // Align both operands to the same decimal precision
            max_decimal = (decimal1 > decimal2) ? decimal1 : decimal2;

            if (align_decimal(&head1, &tail1, max_decimal - decimal1) == FAILURE)
                break;

            if (align_decimal(&head2, &tail2, max_decimal - decimal2) == FAILURE)
                break;

            // Perform addition or subtraction based on operand signs
            if (oper == '+')
            {
                result = addition(head1, tail1, head2, tail2, sign1, sign2, &headR, &tailR);
            }
            else
            {
                result = addition(head1, tail1, head2, tail2, sign1, -sign2, &headR, &tailR);
            }

            // Display the result with the correct decimal precision
            if (result != FAILURE)
            {
                printf("Result: ");
                print_decimal_result(headR, tailR, max_decimal, result);
            }

            break;
        }

        case 'x':
        case 'X':
        case '*':
        {
            int result_decimal;

            // Calculate the decimal precision of the multiplication result
            result_decimal = decimal1 + decimal2;

            result = multiplication(tail1, tail2, &headR, &tailR);

            // Display the multiplication result
            if (result != FAILURE)
            {
                printf("Result: ");
                print_decimal_result(headR,tailR, result_decimal, sign1 * sign2);
            }

            break;
        }

        case '/':
        {
            // Calculate quotient and remainder using the division function
            result = division(head1, tail1, head2, tail2, decimal1, decimal2, oper, &headQ, &tailQ, &headRem, &tailRem);

            // Display quotient with four decimal places
            if (result == SUCCESS)
            {
                printf("Quotient: ");
                print_decimal_result(headQ, tailQ, 4, sign1 * sign2);
            }

            break;
        }

        case '%':
        {
            int max_decimal = (decimal1 > decimal2) ?decimal1 : decimal2;

            // Calculate quotient and remainder for modulus operation
            result = division(head1, tail1, head2, tail2,decimal1, decimal2, oper,&headQ, &tailQ, &headRem, &tailRem);

            // Display remainder with the original maximum decimal precision
            if (result == SUCCESS)
            {
                printf("Remainder: ");
                print_decimal_result(headRem,tailRem, max_decimal, sign1);
            }

            break;
        }

        default:
            printf("Invalid operator\n");
    }

    return SUCCESS;
}
