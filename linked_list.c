#include "header.h"
extern char input_string[100];
extern int job_counter;
extern pid_t pid;
//inserting node at last
int insert_at_last(Slist **head, int pid)
{
    //creating memory for new node
    Slist * new = malloc(sizeof(Slist));
    //declaring members
    new->pid = pid; 
    ++job_counter;
    new->job_num = job_counter;
    new->status = STOPPED_PROCESS;
    new->input = malloc(strlen(input_string)+1);
    strcpy(new->input, input_string);
    new->link = NULL;
    //if no nodes yet
    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }
    //traversing till last and inserting
    Slist * temp = *head;
    while(temp->link)
    {
        temp = temp->link;
    }
    temp->link = new;
    
    return SUCCESS;
}

//deleting the last node
int sl_delete_last(Slist **head)
{
    //if no node pewsent
    if(*head == NULL)
        return FAILURE;
        
    //if only one node
    Slist * temp = *head;
    if((temp)->link == NULL)
    {
        free(temp);
        *head = NULL;
        job_counter = 0;
        
        return SUCCESS;
    }
    //traversing to the last node
    else
    {
        Slist * prev = NULL;
        while((temp)->link)
        {
            prev = (temp);
            temp = (temp)->link; 
        }
        (prev)->link = NULL;
        free(temp);
        
        return SUCCESS;
    }
}

//printing thelinked list
void print_list(Slist *head)
{
    //if no list
	if (head == NULL)
	{
		return;
	}
    else
    {   
	    while (head)		
	    {
            if(head->status == RUNNING_PROCESS)
                printf("[%d]   Running         %s\n",head->job_num, head -> input);
            else
                printf("[%d]   Stopped         %s\n",head->job_num, head -> input);
		    head = head -> link;
	    }

    }
}