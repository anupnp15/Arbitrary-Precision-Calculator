
#include "apc.h"
#include <limits.h>

// Performs division or modulus using repeated subtraction.
int division(node *head1, node *tail1, node *head2, node *tail2, int decimal1, int decimal2, char oper,node **headQ, node **tailQ,node **headRem, node **tailRem)
{
    node *dividendHead = NULL;
    node *dividendTail = NULL;

    node *divisorHead = NULL;
    node *divisorTail = NULL;

    node *tempHead = NULL;
    node *tempTail = NULL;

    int count = 0;
    int max_decimal;

    (void)tail1;
    (void)tail2;

    *headQ = NULL;
    *tailQ = NULL;
    *headRem = NULL;
    *tailRem = NULL;

    // Create a copy of the dividend.
    while (head1 != NULL)
    {
        if (insert_last(&dividendHead, &dividendTail, head1->data) == FAILURE)
            goto failure;

        head1 = head1->next;
    }

    // Create a copy of the divisor.
    while (head2 != NULL)
    {
        if (insert_last(&divisorHead, &divisorTail, head2->data) == FAILURE)
            goto failure;

        head2 = head2->next;
    }

    // Remove unnecessary leading zeros from both operands.
    remove_pre_zeros(&dividendHead);
    remove_pre_zeros(&divisorHead);

    // Check whether the divisor is zero.
    if (divisorHead == NULL ||
        (divisorHead->data == 0 && divisorHead->next == NULL))
    {
        printf("Division by zero is not allowed\n");
        goto failure;
    }

    if (oper == '/')
    {
        // Adjust decimal positions to generate four decimal places in quotient.
        if (append_zeros(&dividendHead, &dividendTail, decimal2 + 4) == FAILURE)
            goto failure;

        if (append_zeros(&divisorHead, &divisorTail, decimal1) == FAILURE)
            goto failure;
    }
    else if (oper == '%')
    {
        // Align both operands to the same decimal count.
        max_decimal = (decimal1 > decimal2) ? decimal1 : decimal2;

        if (append_zeros(&dividendHead, &dividendTail,  max_decimal - decimal1) == FAILURE)
            goto failure;

        if (append_zeros(&divisorHead, &divisorTail,max_decimal - decimal2) == FAILURE)
            goto failure;
    }

    // Remove leading zeros after decimal alignment.
    remove_pre_zeros(&dividendHead);
    remove_pre_zeros(&divisorHead);

    // Repeatedly subtract the divisor from the dividend.
    while (compare_list(dividendHead, divisorHead) != OPERAND2)
    {
        // Prevent quotient count from overflowing an integer.
        if (count == INT_MAX)
            goto failure;

        if (subtraction(dividendTail, divisorTail,&tempHead, &tempTail) == FAILURE)
            goto failure;

        // Replace the dividend with the subtraction result.
        delete_list(&dividendHead, &dividendTail);

        dividendHead = tempHead;
        dividendTail = tempTail;

        tempHead = NULL;
        tempTail = NULL;

        count++;
    }

    // Convert the quotient count into a linked list.
    if (count == 0)
    {
        if (insert_first(headQ, tailQ, 0) == FAILURE)
            goto failure;
    }

    while (count > 0)
    {
        if (insert_first(headQ, tailQ, count % 10) == FAILURE)
            goto failure;

        count = count / 10;
    }

    remove_pre_zeros(headQ);

    // Transfer the remaining dividend as the remainder.
    *headRem = dividendHead;
    *tailRem = dividendTail;

    dividendHead = NULL;
    dividendTail = NULL;

    // Release the temporary divisor list.
    delete_list(&divisorHead, &divisorTail);

    return SUCCESS;

failure:

    // Release allocated lists if any operation fails.
    delete_list(&dividendHead, &dividendTail);
    delete_list(&divisorHead, &divisorTail);
    delete_list(&tempHead, &tempTail);

    delete_list(headQ, tailQ);
    delete_list(headRem, tailRem);

    return FAILURE;
}
