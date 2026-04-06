#include "header.h"
extern char input_string[100];
extern char prompt[100];
extern pid_t pid;


//to count no of jobs
int job_counter;        

//initialize the header to NULL
Slist *head = NULL;

void signal_handler(int signum) 
{
    //Interrupt Signal
    if ((signum == SIGINT))
    {
        
        if(input_string[0] == '\0')
        {
            printf(ANSI_COLOR_GREEN "\n%s" ANSI_COLOR_RESET, prompt);
            fflush(stdout);
        }
    }
    //Stop Signal
    else if (signum == SIGTSTP)
    {
       if(input_string[0] == '\0')
       {
            printf(ANSI_COLOR_GREEN "\n%s" ANSI_COLOR_RESET, prompt);
            fflush(stdout);
       }
       else if (strcmp(input_string, "fg") != 0 && strcmp(input_string, "bg") != 0 && strcmp(input_string, "jobs") != 0)
       {
            //to check if process is alreay present in LL
            int in_list = 0;
            Slist * temp = head;
            while(temp)
            {
                //If process already present in jobs
                if(temp->pid == pid)
                {
                    in_list = 1;
                    temp->status = STOPPED_PROCESS;
                    printf("\n[%d]    Stopped         %s\n",temp->job_num, temp->input);
                    break;
                }
                temp = temp->link;
            }
            //If process is not present in jobs yet
            if(!in_list)
            {
                //inserting the process into LL
                insert_at_last(&head, pid);
                printf("\n[%d]+   Stopped         %s\n",job_counter,input_string);
            }
       }
    }
    //Interrupt from Child
    else if (signum == SIGCHLD)
    {
        pid_t id;
        //waiting for the child
        while(id = waitpid(-1, NULL, WNOHANG)>0)
        {
            Slist * temp = head;
            while(temp)
            {
                if(temp->pid == id)
                {
                    printf("Process %s completed\n",input_string);
                    printf(ANSI_COLOR_GREEN "\n%s" ANSI_COLOR_RESET, prompt);
                    fflush(stdout);
                    break;
                }
                temp = temp->link;
            }
            //deleting process after completing
            sl_delete_last(&head);
        }
    }
}

//builtin commands (fg, bg, jobs) signal handler
void bincmd_signal_handler(char * input_string)
{
    //fg command(running the process in foreground)
    if(!(strcmp(input_string, "fg")))
    {
        if(head == NULL)
        {
            printf("-bash: fg: current: no such job\n");
            return;
        }
        Slist * temp = head;
        //traversing to the last node
        while(temp->link != NULL)
        {
            temp = temp->link;
        }
        int id = temp->pid;
        pid = id;
        printf("%s\n",temp->input);
        //continuing the process
        kill(id, SIGCONT);
        int status;
        waitpid(id,&status, WUNTRACED);
        //after process completes deleting it
        if(!WIFSTOPPED(status))
            sl_delete_last(&head);

    }
    //bg command(running the process in background)
    else if(!(strcmp(input_string, "bg")))
    {
        //fetching last child pid
        if(head == NULL)
        {
            printf("-bash: bg: current: no such job\n");
            return;
        }
        Slist * temp = head;
        //traversing to the last node
        while(temp->link != NULL)
        {
            temp = temp->link;
        }
        int id = temp->pid;
        temp->status = RUNNING_PROCESS;
        printf("[%d]+         %s &\n",temp->job_num, temp->input);

        //continuing the process
        kill(id, SIGCONT);
        signal(SIGCHLD, signal_handler);
    }
    //jobs - listing the stopped processes
    else if(!(strcmp(input_string, "jobs")))
    {
        print_list(head);
    }
}

