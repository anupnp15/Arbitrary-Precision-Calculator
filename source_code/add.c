
#include "apc.h"

// Performs addition of two operands, handling positive and negative signs.
int addition(node *head1, node *tail1, node *head2, node *tail2,int sign1, int sign2, node **headR, node **tailR)
{
    node *temp1 = tail1;
    node *temp2 = tail2;

    int carry = 0;
    int sum, digit;
    int result;
    int result_sign;

    // Add both operands when their signs are the same.
    if (sign1 == sign2)
    {
        while (temp1 != NULL || temp2 != NULL)
        {
            sum = carry;

            // Add the current digit of the first operand.
            if (temp1 != NULL)
            {
                sum += temp1->data;
                temp1 = temp1->prev;
            }

            // Add the current digit of the second operand.
            if (temp2 != NULL)
            {
                sum += temp2->data;
                temp2 = temp2->prev;
            }

            // Calculate the result digit and carry.
            digit = sum % 10;
            carry = sum / 10;

            // Insert each result digit at the beginning of the list.
            if (insert_first(headR, tailR, digit) == FAILURE)
            {
                delete_list(headR, tailR);
                return FAILURE;
            }
        }

        // Insert the remaining carry, if any.
        if (carry != 0)
        {
            if (insert_first(headR, tailR, carry) == FAILURE)
            {
                delete_list(headR, tailR);
                return FAILURE;
            }
        }

        result_sign = sign1;
    }
    else
    {
        // Compare magnitudes when the operand signs are different.
        result = compare_list(head1, head2);

        if (result == SAME)
        {
            // Equal magnitudes with opposite signs produce zero.
            if (insert_first(headR, tailR, 0) == FAILURE)
                return FAILURE;

            result_sign = 1;
        }
        else if (result == OPERAND1)
        {
            // Subtract the smaller operand from the first operand.
            if (subtraction(tail1, tail2, headR, tailR) == FAILURE)
                return FAILURE;

            result_sign = sign1;
        }
        else
        {
            // Subtract the smaller operand from the second operand.
            if (subtraction(tail2, tail1, headR, tailR) == FAILURE)
                return FAILURE;

            result_sign = sign2;
        }
    }

    // Remove unnecessary leading zeros from the result.
    remove_pre_zeros(headR);

    // Return a positive sign for zero.
    if (*headR != NULL && (*headR)->data == 0 && (*headR)->next == NULL)
    {
        return 1;
    }

    return result_sign;
}