//Header files
#include "header.h"
//main function
int pipes(int argc, char * argv[])
{
    //CLA Validation
    if(argc<3)
    {
        printf("Invalid no of arguments\n");
        return -1;
    }
    //command index array
    int arr[argc];
    arr[0] = 0;
    //Making array elements to zero
    for(int i=1;i<argc;i++)
    {
        arr[i] = 0;
    }
    
    //total no of commands

    int cmd_count=1;
    int arr_index = 1;
    for(int i=1;i<argc;i++)
    {
        if(!(strcmp(argv[i], "|")))
        {
            argv[i] = NULL;
            //storing command index
            arr[arr_index] = i+1;
            //printf("arr[%d]->%d\n", arr_index, arr[arr_index]);
            arr_index++;
            cmd_count++;
        }
    }
    //printf("cmd count ->%d\n", cmd_count);
    //pipe index array
    int pipefd[2];
    int backupin = dup(0);
    int backupout = dup(1);
    
    for(int i=0; i<cmd_count; i++)
    {
        if(i != (cmd_count-1))
            pipe(pipefd);       //creating pipe
            
        //creating child using fork
        pid_t ret = fork();

        if(ret>0)               //parent
        {
            if(i != (cmd_count-1))
            {
                close(pipefd[1]);
                dup2(pipefd[0], 0);
                close(pipefd[0]);
            }
            
        }
        else if(ret == 0)       //child
        {
            if(i != (cmd_count-1))
            {
                close(pipefd[0]);
                dup2(pipefd[1], 1);
            }
            //executing the command
            execvp(argv[arr[i]],argv+arr[i]);
        }
    }
    //parent waiting for child
    for(int i=0;i<cmd_count;i++)
    {
        wait(NULL);
    }

    dup2(backupin, 0);
    dup2(backupout, 1);
}