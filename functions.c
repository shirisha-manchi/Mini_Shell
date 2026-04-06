#include "header.h"
extern int status;
extern char *external_commands[153];
extern char prompt[100];
//built in commands array
char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
                    "set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
                    "exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", "clear", "$SHELL", NULL};

// getting 1st word from command
char *get_command(char *input_string, char *command)
{
    int i = 0;
    while (input_string[i] != ' ' && input_string[i] != '\0')
    {
        command[i] = input_string[i];
        i++;
    }
    command[i] = '\0';

    return command;
}

// extracting external commands from external_commands.txt
void extract_external_commands(char **external_commands)
{
    //open file in read mode
    int fd = open("external_commands.txt", O_RDONLY);
    if(fd == -1)
        perror("open");
    int i = 0, index = 0;
    char buf[50];
    char ch;
    //reading character by charater
    while (read(fd, &ch, 1) > 0)
    {
        //checking end of command
        if (ch == '\n')
        {
            buf[i] = '\0';
            external_commands[index] = malloc(strlen(buf) + 1);
            //adding to the array
            strcpy(external_commands[index], buf);
            index++;
            i = 0;
        }
        else
        {
            buf[i++] = ch;
        }
    }
    // Handle the last line if it doesn't end in \n
    if (i > 0)
    {
        buf[i] = '\0';
        external_commands[index] = malloc(strlen(buf) + 1);
        strcpy(external_commands[index], buf);
        index++;
    }
    //last block of array storing NULL
    external_commands[index] = NULL;
    close(fd);
}
// checking command type
int check_command_type(char *command)
{
    int i = 0;
    //checking if command is builtin
    while (builtins[i])
    {
        if (!(strcmp(command, builtins[i])))
            return BUILTIN;
        i++;
    }
    //checking if command is external
    i = 0;
    while (external_commands[i])
    {
        if (!(strcmp(command, external_commands[i])))
            return EXTERNAL;
        i++;
    }

    return NO_COMMAND;
}

//Executing internal commands
void execute_internal_commands(char *input_string)
{
    // exit cmd
    if (!(strcmp(input_string, "exit")))
        exit(0);
    // pwd cmd
    else if (!strcmp(input_string, "pwd"))
    {
        char buf[100];
        getcwd(buf, 100);
        printf("%s\n", buf);
    }
    // cd cmd
    else if(strstr(input_string, "cd") != NULL)
    { 
        int ret = chdir(input_string+3);
    }
    //clear
    else if(!strcmp(input_string, "clear"))
    {
        system("clear");
    }
    else if(strstr(input_string, "echo ")!= NULL)
    {
        //echo $$
        if(!strcmp(input_string, "echo $$"))
        {
            printf("%d\n", getpid());
        }
        //echo $?
        else if (!strcmp(input_string, "echo $?"))
        {
            if (WIFEXITED(status))
            {
                printf("%d\n", WEXITSTATUS(status));
            }
            else
            {
                printf("%d\n", status);
            }
        }
        //echo $SHELL 
        else if (!strcmp(input_string, "echo $SHELL"))
        {
            char buf[100];
            getcwd(buf, 100);
            printf("%s\n", buf);
        }
        else
        {
            char buf[100];
            char *ptr = strchr(input_string, ' ');
            strcpy(buf, ptr+1);
            printf("%s\n", buf);
        }
    }
}

//executing external commands
void execute_external_commands(char *input_string)
{
    char temp_string[50];
    strcpy(temp_string, input_string);

    char *args[30];
    int i = 0, pipe_flag = 0;
    //storing user input as tokens in 2d array
    char *token = strtok(temp_string, " ");
    while (token != NULL)
    {
        //checking if pipe exist
        if (!(strcmp(token, "|")))
            pipe_flag++;

        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;
    int argc = i;

    //if pipes exist then executing by pipes() function
    if (pipe_flag)
    {
        pipes(argc, args);
        exit(0);
    }
    //executing by execvp()
    else
    {
        if (execvp(args[0], args) == -1)
        {
            perror("execvp");
            exit(1);
        }
    }
}