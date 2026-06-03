/*
Name : Gurukiran Angadi
Date : 09/04/2026
Project Name : Arbitrary Precision Calculator (APC)

Description : This project performs arithmetic operations on very large numbers
using a doubly linked list where each node stores a single digit.
*/
#include "apc.h"

int main(int argc, char *argv[])
{
	/* Pointers for operand1, operand2 and result lists */
	node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;

	/* Variables to store sign of operands */
	int sign1 = 1, sign2 = 1;

	/* Validate number of command line arguments */
	if (argc != 4)
	{
		printf("ERROR : Input must contains \" ./a.out <operand1> <operator> <operand 2>\" \n");
		return FAILURE;
	}
	else
	{
		/* Check sign of operand1 */
		if (argv[1][0] == '-')
		{
			sign1 = -1;
			argv[1]++;
		}
		else if (argv[1][0] == '+')
		{
			argv[1]++;
		}

		/* Check sign of operand2 */
		if (argv[3][0] == '-')
		{
			sign2 = -1;
			argv[3]++;
		}
		else if (argv[3][0] == '+')
		{
			argv[3]++;
		}

		/* Validate operand1 (only digits allowed) */
		for (int i = 0; argv[1][i] != '\0'; i++)
		{
			if (argv[1][i] < '0' || argv[1][i] > '9')
			{
				printf("ERROR: Invalid operand1\n");
				return FAILURE;
			}
		}

		/* Validate operator length */
		if (strlen(argv[2]) != 1)
		{
			printf("Invalid operator\n");
			return FAILURE;
		}

		/* Validate operator type */
		if (argv[2][0] == '+' || argv[2][0] == '-' || argv[2][0] == '/' || argv[2][0] == 'x' || argv[2][0] == 'X' || argv[2][0] == '*')
		{
		}
		else
		{
			printf("Invalid operator...\n");
			return FAILURE;
		}

		/* Validate operand2 (only digits allowed) */
		for (int i = 0; argv[3][i] != '\0'; i++)
		{
			if (argv[3][i] >= '0' && argv[3][i] <= '9')
			{
				continue;
			}
			else
			{
				printf("ERROR: Invalid operand2\n");
				return FAILURE;
			}
		}
	}

	/* Convert operands into doubly linked lists */
	create_list(argv[1], &head1, &tail1);
	create_list(argv[3], &head2, &tail2);

	/* Remove leading zeros from operands */
	remove_pre_zeros(&head1);
	remove_pre_zeros(&head2);

	char oper = argv[2][0];

	/* Perform operation based on operator */
	switch (oper)
	{
	case '+':
	{
		int result_sign = 1;

		/* Same sign → Addition */
		if (sign1 == sign2)
		{
			result_sign = sign1;
			addition(tail1, tail2, &headR, &tailR);
		}
		else
		{
			/* Different sign → Subtraction */
			int ret = compare_list(head1, head2);

			if (ret == OPERAND1)
			{
				result_sign = sign1;
				subtraction(tail1, tail2, &headR, &tailR);
			}
			else if (ret == OPERAND2)
			{
				result_sign = sign2;
				subtraction(tail2, tail1, &headR, &tailR);
			}
			else
			{
				printf("0\n");
				break;
			}
		}

		/* Print sign if result is negative */
		if (result_sign == -1)
			printf("-");

		print_list(headR);
		break;
	}

	case '-':
	{
		int result_sign = 1;

		/* Different sign → Addition */
		if (sign1 != sign2)
		{
			result_sign = sign1;
			addition(tail1, tail2, &headR, &tailR);
		}
		else
		{
			/* Same sign → Subtraction */
			int ret = compare_list(head1, head2);

			if (ret == OPERAND1)
			{
				result_sign = sign1;
				subtraction(tail1, tail2, &headR, &tailR);
			}
			else if (ret == OPERAND2)
			{
				result_sign = -sign1;
				subtraction(tail2, tail1, &headR, &tailR);
			}
			else
			{
				printf("0\n");
				break;
			}
		}

		/* Print sign if result is negative */
		if (result_sign == -1)
			printf("-");

		print_list(headR);
		break;
	}
     
	case '*':
	case 'x':
	case 'X':
	{
		/* Result sign for multiplication */
		int result_sign = sign1 * sign2;

		multiplication(tail1, tail2, &headR, &tailR);

		/* Print sign if result is negative and not zero */
		if (headR && !(headR->data == 0 && headR->next == NULL))
		{
			if (result_sign == -1)
				printf("-");
		}

		print_list(headR);
		break;
	}

	case '/':
	{
		/* Check division by zero */
		if (head2->data == 0 && head2->next == NULL)
		{
			printf("ERROR: Division by zero\n");
			return FAILURE;
		}

		int result_sign = sign1 * sign2;

		division(head1, head2, &headR, &tailR);

		/* Print sign if result is negative */
		if (result_sign == -1 && !(headR->data == 0 && headR->next == NULL))
			printf("-");

		print_list(headR);
		break;
	}

	default:
		printf("Invalid operator\n");
	}
}