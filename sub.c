#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
   /* Temporary pointers to traverse operand lists */
   node *temp1 = tail1;
   node *temp2 = tail2;

   /* Variable to handle borrow */
   int borrow = 0;

   /* Traverse operand1 until all digits are processed */
   while(temp1)
   {
      int d1 = temp1->data;
      int d2 = 0;

      /* Get digit from operand2 if available */
      if(temp2 != NULL)
      {
         d2 = temp2->data;
      }

      /* Apply previous borrow */
      d1 = d1 - borrow;

      /* Check if borrow is required */
      if(d1 < d2)
      {
         d1 = d1 + 10;
         borrow = 1;
      }
      else
      {
         borrow = 0;
      }

      /* Calculate result digit */
      int digit = d1 - d2;

      /* Insert digit at beginning of result list */
      insert_first(headR, tailR, digit);

      /* Move to previous nodes */
      temp1 = temp1->prev;

      if(temp2 != NULL)
      {
         temp2 = temp2->prev;
      }
   }

   /* Remove leading zeros from result */
   remove_pre_zeros(headR);
}