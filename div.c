#include "apc.h"

void division(node *head1, node *head2, node **headR, node **tailR)
{
    /* List to store current dividend portion */
    node *head_OPR1 = NULL, *tail_OPR1 = NULL;

    /* List to store subtraction result */
    node *head_SR = NULL, *tail_SR = NULL;

    /* Pointer to traverse operand1 */
    node *LI_temp = head1;

    /* Pointer to get tail of operand2 */
    node *tail_OPR2 = head2;

    int sub_count = 0;

    /* Move to tail of operand2 */
    while (tail_OPR2 && tail_OPR2->next != NULL)
    {
        tail_OPR2 = tail_OPR2->next;
    }

    /* Traverse digits of operand1 */
    while (LI_temp != NULL)
    {
        /* Build partial dividend */
        insert_last(&head_OPR1, &tail_OPR1, LI_temp->data);

        /* If divisor is greater, quotient digit becomes 0 */
        if (compare_list(head_OPR1, head2) == OPERAND2)
        {
            if (*headR != NULL)
            {
                insert_last(headR, tailR, 0);
            }

            LI_temp = LI_temp->next;
            continue;
        }

        /* Remove leading zeros */
        remove_pre_zeros(&head_OPR1);

        /* Perform repeated subtraction */
        while (compare_list(head_OPR1, head2) == OPERAND1 ||
               compare_list(head_OPR1, head2) == SAME)
        {
            subtraction(tail_OPR1, tail_OPR2, &head_SR, &tail_SR);

            sub_count++;

            /* Update dividend with subtraction result */
            head_OPR1 = head_SR;
            tail_OPR1 = tail_SR;

            head_SR = NULL;
            tail_SR = NULL;

            remove_pre_zeros(&head_OPR1);

            /* Update tail of new dividend */
            if (head_OPR1 != NULL)
            {
                tail_OPR1 = head_OPR1;
                while (tail_OPR1->next != NULL)
                {
                    tail_OPR1 = tail_OPR1->next;
                }
            }
        }

        /* Store quotient digit */
        insert_last(headR, tailR, sub_count);

        sub_count = 0;
        LI_temp = LI_temp->next;
    }

    /* If quotient is empty, result is 0 */
    if (*headR == NULL)
    {
        insert_last(headR, tailR, 0);
    }

    /* Remove leading zeros from quotient */
    remove_pre_zeros(headR);
}