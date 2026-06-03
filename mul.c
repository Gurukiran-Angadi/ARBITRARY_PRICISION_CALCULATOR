#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    /* Pointer to traverse operand1 from tail */
    node *temp1 = tail1;

    /* Pointer to traverse operand2 */
    node *temp2;

    /* List to store partial multiplication result */
    node *headR1 = NULL, *tailR1 = NULL;

    /* List to store accumulated result */
    node *headR2 = NULL, *tailR2 = NULL;

    /* List used during addition of partial results */
    node *head_AR = NULL, *tail_AR = NULL;

    int carry = 0, count = 0;
    int product, digit;

    /* Traverse operand1 digits */
    while(temp1)
    {
        temp2 = tail2;
        carry = 0;

        /* Reset partial result list */
        headR1 = tailR1 = NULL;

        /* Add zeros based on position (place value) */
        for(int i = 0; i < count; i++)
        {
            insert_last(&headR1, &tailR1, 0);
        }

        /* Multiply digit of operand1 with operand2 */
        while(temp2)
        {
            product = temp1->data * temp2->data + carry;

            digit = product % 10;
            carry = product / 10;

            insert_first(&headR1, &tailR1, digit);

            temp2 = temp2->prev;
        }

        /* Insert remaining carry if present */
        if(carry > 0)
        {
            insert_first(&headR1, &tailR1, carry);
        }

        /* If first partial result, assign directly */
        if(headR2 == NULL)
        {
            headR2 = headR1;
            tailR2 = tailR1;
        }
        else
        {
            /* Add partial result to accumulated result */
            addition(tailR1, tailR2, &head_AR, &tail_AR);

            delete_list(&headR1, &tailR1);
            delete_list(&headR2, &tailR2);

            headR2 = head_AR;
            tailR2 = tail_AR;

            head_AR = tail_AR = NULL;
        }

        /* Move to next digit of operand1 */
        temp1 = temp1->prev;
        count++;
    }

    /* Assign final result */
    *headR = headR2;
    *tailR = tailR2;

    /* Remove leading zeros from result */
    remove_pre_zeros(headR);
}