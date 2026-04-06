#ifndef MAIN_H
#define MAIN_H

//header files
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdio_ext.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
 
//Macros
#define BUILTIN		    1
#define EXTERNAL	    2
#define NO_COMMAND      3
#define SUCCESS         1
#define FAILURE         0
#define RUNNING_PROCESS 1       
#define STOPPED_PROCESS 0

//creating a SLL
typedef struct node
{
    int job_num;        
    int status;         
    pid_t pid;          
    char *input;        
    struct node *link;  
} Slist;

//colours
#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

//Function Prototypes
void scan_input(char *prompt, char *input_string);
char * get_command(char *input_string, char*command);
int check_command_type(char *command);
void execute_internal_commands(char *input_string);
void execute_external_commands(char * input_string);
void signal_handler(int sig_num);
void extract_external_commands(char **external_commands);
int pipes(int argc, char * argv[]);
int insert_at_last(Slist **head, int data);
int sl_delete_last(Slist **head);
void print_list(Slist *head);
void bincmd_signal_handler(char * input_string);

#endif