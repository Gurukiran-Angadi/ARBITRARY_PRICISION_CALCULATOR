#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    /* Temporary pointers to traverse operand lists from tail */
    node *temp1 = tail1;
    node *temp2 = tail2;

    /* Variable to store carry during addition */
    int carry = 0;
    int digit;

    /* Traverse both lists until all digits are processed */
    while (temp1 != NULL || temp2 != NULL)
    {
        int d1 = 0, d2 = 0;

        /* Get digit from operand1 */
        if (temp1)
        {
            d1 = temp1->data;
            temp1 = temp1->prev;
        }

        /* Get digit from operand2 */
        if (temp2)
        {
            d2 = temp2->data;
            temp2 = temp2->prev;
        }

        /* Add digits along with carry */
        int sum = d1 + d2 + carry;

        /* Store result digit */
        digit = sum % 10;

        /* Update carry */
        carry = sum / 10;

        /* Insert digit at beginning of result list */
        insert_first(headR, tailR, digit);
    }

    /* Insert remaining carry if present */
    if(carry)
    {
        insert_first(headR, tailR, carry);
    }
}