
#include "apc.h"

// Performs subtraction of two operands using borrow.
int subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1;
    node *temp2 = tail2;

    int borrow = 0;
    int diff;

    // Traverse both operands from the least significant digit.
    while (temp1 != NULL)
    {
        diff = temp1->data - borrow;

        // Subtract the corresponding digit of the second operand.
        if (temp2 != NULL)
        {
            diff = diff - temp2->data;
            temp2 = temp2->prev;
        }

        // Reset borrow before checking the current difference.
        borrow = 0;

        // Handle negative difference by borrowing from the next digit.
        if (diff < 0)
        {
            diff = diff + 10;
            borrow = 1;
        }

        // Insert the result digit at the beginning of the list.
        if (insert_first(headR, tailR, diff) == FAILURE)
        {
            delete_list(headR, tailR);
            printf("Memory allocation failed\n");
            return FAILURE;
        }

        temp1 = temp1->prev;
    }

    // Remove unnecessary leading zeros from the result.
    remove_pre_zeros(headR);

    return SUCCESS;
}
