
#include "apc.h"

// Performs multiplication using repeated partial products.
int multiplication(node *tail1, node *tail2,node **headR, node **tailR)
{
    int product, digit, carry;
    int count = 0;
    int i;

    node *temp1;
    node *temp2;

    node *headTemp = NULL;
    node *tailTemp = NULL;

    node *headSum = NULL;
    node *tailSum = NULL;

    *headR = NULL;
    *tailR = NULL;

    // Check whether both operands are available.
    if (tail1 == NULL || tail2 == NULL)
        return FAILURE;

    // Traverse the second operand from right to left.
    for (temp2 = tail2; temp2 != NULL; temp2 = temp2->prev)
    {
        carry = 0;

        headTemp = NULL;
        tailTemp = NULL;

        // Generate a partial product by multiplying each digit.
        for (temp1 = tail1; temp1 != NULL; temp1 = temp1->prev)
        {
            product = (temp2->data * temp1->data) + carry;

            digit = product % 10;
            carry = product / 10;

            if (insert_first(&headTemp, &tailTemp, digit) == FAILURE)
                goto failure;
        }

        // Insert the remaining carry, if any.
        if (carry != 0)
        {
            if (insert_first(&headTemp, &tailTemp, carry) == FAILURE)
                goto failure;
        }

        // Append zeros based on the position of the current digit.
        for (i = 0; i < count; i++)
        {
            if (insert_last(&headTemp, &tailTemp, 0) == FAILURE)
                goto failure;
        }

        // Store the first partial product as the initial result.
        if (*headR == NULL)
        {
            *headR = headTemp;
            *tailR = tailTemp;

            headTemp = NULL;
            tailTemp = NULL;
        }
        else
        {
            // Add the current partial product to the existing result.
            if (addition(*headR, *tailR,headTemp, tailTemp, 1, 1, &headSum, &tailSum) != SUCCESS)
                goto failure;

            // Delete the old result and temporary partial product.
            delete_list(headR, tailR);
            delete_list(&headTemp, &tailTemp);

            // Update the result pointers with the new sum.
            *headR = headSum;
            *tailR = tailSum;

            headSum = NULL;
            tailSum = NULL;
        }

        count++;
    }

    // Remove unnecessary leading zeros from the final result.
    remove_pre_zeros(headR);

    return SUCCESS;

failure:

    // Release allocated lists if any operation fails.
    delete_list(&headTemp, &tailTemp);
    delete_list(&headSum, &tailSum);
    delete_list(headR, tailR);

    return FAILURE;
}

// Calculates factorial by repeatedly multiplying the current result.
int factorial(int n, node **headR, node **tailR)
{
    node *headNum = NULL, *tailNum = NULL;
    node *headTemp = NULL, *tailTemp = NULL;

    int i, decimal = 0;
    char str[20];

    *headR = NULL;
    *tailR = NULL;

    // Initialize the result with 1.
    if (insert_last(headR, tailR, 1) == FAILURE)
        return FAILURE;

    // Multiply the result by each integer from 2 to n.
    for (i = 2; i <= n; i++)
    {
        sprintf(str, "%d", i);

        // Convert the current integer into a linked list.
        create_list(str, &headNum, &tailNum, &decimal);

        // Multiply the current result by the new number.
        if (multiplication(*tailR, tailNum,&headTemp, &tailTemp) == FAILURE)
        {
            delete_list(&headNum, &tailNum);
            delete_list(headR, tailR);
            return FAILURE;
        }

        // Replace the old result with the new multiplication result.
        delete_list(headR, tailR);
        delete_list(&headNum, &tailNum);

        *headR = headTemp;
        *tailR = tailTemp;

        headTemp = NULL;
        tailTemp = NULL;
    }

    return SUCCESS;
}