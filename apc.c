#include "apc.h"

/* Insert node at the beginning of the list */
int insert_first(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));

    /* Check memory allocation */
    if(!new)
    {
        return FAILURE;
    }

    /* If list is empty */
    if(*head == NULL)
    {
        new->prev=NULL;
        new->data=data;
        new->next=NULL;
        *head=*tail=new;
        return SUCCESS;
    }

    /* Insert node at beginning */
    new->next=*head;
    new->prev=NULL;
    new->data=data;
    (*head)->prev=new;
    *head=new;

    return SUCCESS;
}

/* Insert node at the end of the list */
int insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));

    /* Check memory allocation */
    if(!new)
    {
        return FAILURE;
    }

    /* If list is empty */
    if(*head == NULL)
    {
        new->prev=NULL;
        new->data=data;
        new->next=NULL;
        *head=*tail=new;
        return SUCCESS;
    }

    /* Insert node at last */
    new->next=NULL;
    new->prev=*tail;
    new->data=data;
    (*tail)->next=new;
    *tail=new;

    return SUCCESS;
}

/* Delete entire list and free memory */
int delete_list(node **head, node **tail)
{
    if(*head==NULL)
    {
        return FAILURE;
    }
    else
    {
        while(*head!=NULL)
        {
            node *temp = *head;
            *head=(*head)->next;
            free(temp);
        }

        *tail=NULL;
        return SUCCESS;
    }
}

/* Print all digits of the list */
void print_list(node *head)
{
    if(head==NULL)
    {
        printf("INFO : List is empty\n");
    }
    else
    {
        while(head)
        {
            printf("%d",head->data);
            head=head->next;
        }
        printf("\n");
    }
}

/* Convert operand string into doubly linked list */
void create_list(char *opr, node **head, node **tail)
{
    int i = 0;

    while (opr[i] != '\0')
    {
        int digit = opr[i] - '0';

        node *new = malloc(sizeof(node));
        if (!new)
        {
            return;
        }

        new->data = digit;
        new->next = NULL;

        /* If list is empty */
        if (*head == NULL)
        {
            *head = new;
            *tail = new;
            new->prev=NULL;
        }
        else
        {
            /* Insert node at end */
            (*tail)->next = new;
            new->prev=*tail;
            *tail = new;
        }

        i++;
    }
}

/* Calculate length of the list */
int list_len(node *head)
{
    int count=0;

    while(head)
    {
        count++;
        head=head->next;
    }

    return count;
}

/* Compare two operand lists */
int compare_list(node *head1, node *head2)
{
    int list1_len=list_len(head1);
    int list2_len=list_len(head2);

    /* Compare based on length */
    if(list1_len > list2_len)
    {
        return OPERAND1;
    }

    if(list1_len < list2_len)
    {
        return OPERAND2;
    }

    else
    {
        /* If lengths equal, compare digit by digit */
        while(head1 && head2)
        {
            if(head1->data > head2->data)
            {
                return OPERAND1;
            }
            else if(head1->data < head2->data)
            {
                return OPERAND2;
            }
            else
            {
                head1=head1->next;
                head2=head2->next;
            }
        }

        return SAME;
    }
}

/* Remove leading zeros from list */
void remove_pre_zeros(node **head)
{
    node *temp;

    while(*head)
    {
        if((*head)->data==0 && (*head)->next!=NULL)
        {
            temp=*head;
            *head=(*head)->next;
            (*head)->prev = NULL;
            free(temp);
        }
        else
        {
            break;
        }
    }
}