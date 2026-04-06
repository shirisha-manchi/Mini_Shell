#include "header.h"
//global variables
extern char prompt[100];
char *external_commands[153];
int status;
pid_t pid;
//scanning input from user
void scan_input(char *prompt, char *input_string)
{
    //redirecting signals to user signal_handler
    signal(SIGINT, signal_handler);
    signal(SIGTSTP, signal_handler);
    signal(SIGCHLD, signal_handler);

    //welcome message
    printf(ANSI_COLOR_CYAN"--------------WELCOME TO MINISHELL----------------\n"ANSI_COLOR_RESET);
    extract_external_commands(external_commands);
    while (1)
    {
        //printing the prompt
        printf(ANSI_COLOR_GREEN"%s"ANSI_COLOR_RESET, prompt);
        //scanning command from user
        scanf("%[^\n]", input_string);
        getchar();
        if(input_string[0] == '\0')
            continue;
        //Prompt String
        if (strstr(input_string, "PS1="))
        {
            //prompt string should not contain spaces
            if (strchr(input_string, ' '))
            {
                printf("command not found\n");
            }
            else
            {
                char *user_prompt = strchr(input_string, '=');
                if(user_prompt)
                    strcpy(prompt, user_prompt + 1);
                else
                    printf("command not found\n");
            }
            continue;
        }

        //built in commands - jobs, bg, fg
        if(!strcmp(input_string,"jobs") || !strcmp(input_string,"fg") || !strcmp(input_string,"bg")){
            bincmd_signal_handler(input_string);
            continue;
        }
        
        //extracting 1st word from user command
        char cmd[50];
        get_command(input_string, cmd);
        int cmd_type = check_command_type(cmd);
        //built in command
        if (cmd_type == BUILTIN)
        {
            execute_internal_commands(input_string);
        }
        //external command
        else if (cmd_type == EXTERNAL)
        {
            //creating child using fork
            pid = fork();
            //parent
            if (pid > 0)
            {
                //parent waiting for child
                waitpid(pid, &status, WUNTRACED);
          
            }
            //child
            if (pid == 0)
            {
                //default action of signals
                signal(SIGINT, SIG_DFL);
                signal(SIGTSTP, SIG_DFL);
                execute_external_commands(input_string);
            }
        }
        else
        {
            printf("%s: command not found\n", cmd);  
        }
    }
}