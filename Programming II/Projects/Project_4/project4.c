/*Program that autogrades other programs and prints out the results*/
#include<stdio.h>
#include<unistd.h>
#include<fcntl.h>
#include<string.h>
#include<sys/wait.h>
#include<sys/time.h>
#include<stdlib.h>
#include<errno.h>
#include<math.h>
#include<signal.h>
#define WORD_SIZE 8
#define ERROR_VALUE -1

typedef struct {
    int error;
    int warning;
    int time;
    int output;
    int seg_fault;
} grades;

int my_read (int fd, void* buffer, int num_bytes);
void init_grades (grades* prog_grades);
void print_grades (grades prog_grades);
int scan_compiler_output (grades* prog_grades, char* program_name, unsigned long int name_length);
int get_arguments (int fd, char* buf);
void store_arguments (char** all_args, int num_args, char* buf, char* program_name, unsigned long int name_length);
static void myhandler(int sig);
int set_alarm (struct itimerval* my_alarm, char* timer);

int main (int argc, char *argv[]) {
    grades prog_grades;
    pid_t pid1,pid2;
    char* name_prog;
    unsigned long int name_length;
    /*File descriptors to be used in various processes*/
    int fd[2];
    int gcc_output;
    int input_file;
    int arguments_file;
    /**/
    int input_size;
    /*See P2 code, variables to search arguments file*/
    char** args_prog;
    char* buffer;
    int num_arguments = 0;
    /**/
    int temp = 0;
    int status;
    struct sigaction my_action = { {0} };
    struct itimerval my_alarm = { {0} };
    
    if (argc != 6) {
        fprintf(stderr, "usage: %s <filename>.c <filename>.args <filename>.in <filename>.out <timeout>\n", argv[0]); 
        return(1);
    }
    init_grades (&prog_grades);
    my_action.sa_handler = &myhandler;
    if (sigaction (SIGALRM, &my_action, NULL) == ERROR_VALUE) {perror("sigaction"); return(ERROR_VALUE);}

    /*Create a duplicate of program name from arguments to adjust
    and use it as a file name*/
    name_length = strlen(argv[1]);
    name_prog = (char*) malloc (name_length + 3);
    strncpy(name_prog, argv[1], name_length);
    name_prog[name_length - 1] = 'e'; name_prog[name_length] = 'r'; name_prog[name_length + 1] = 'r'; name_prog[name_length + 2] = '\0';

    /*First child, P1*/
    pid1 = fork();
    if (pid1 == ERROR_VALUE) {perror("fork"); return(ERROR_VALUE);}
    if (!pid1) {        
        if ((gcc_output = open(name_prog, O_CREAT | O_RDWR | O_TRUNC, S_IRWXU)) == ERROR_VALUE) {perror ("Open"); return(ERROR_VALUE);}
        if (dup2(gcc_output, STDERR_FILENO) == ERROR_VALUE) {perror ("Dup2"); return(ERROR_VALUE);}
        if (close(gcc_output) == ERROR_VALUE) {perror("Close"); return(ERROR_VALUE);}

        name_prog[name_length - 2] = '\0';
        execl ("/usr/bin/gcc", "gcc", "-Wall", "-g", argv[1], "-o", name_prog, NULL);
        perror("Error trying to run gcc");
        return(0);
    }
    if (waitpid(pid1, NULL, 0) == ERROR_VALUE) {perror("Waitpid"); return(ERROR_VALUE);}

    if (scan_compiler_output(&prog_grades, name_prog, name_length) == ERROR_VALUE) {return(ERROR_VALUE);}

    if (prog_grades.error == -100) {
        print_grades (prog_grades);
        free(name_prog);
        return(0);
    }

    if (pipe(fd) == ERROR_VALUE) {perror("pipe"); return(ERROR_VALUE);}

    /*Second child, P2*/
    pid1 = fork();
    if (pid1 == ERROR_VALUE) {perror ("fork"); return(ERROR_VALUE);}
    if (!pid1) {
        /*Redirect stdout to pipe write end*/
        if (dup2(fd[1], STDOUT_FILENO) == ERROR_VALUE) {perror("dup2"); return(ERROR_VALUE);}
        if (close (fd[0]) == ERROR_VALUE) {return(ERROR_VALUE);} if (close (fd[1]) == ERROR_VALUE) {return(ERROR_VALUE);}

        /*Redirect stdin*/
        if ((input_file = open (argv[3], O_RDONLY, S_IRWXU)) == ERROR_VALUE) {perror("error opening"); return(ERROR_VALUE);}
        if (dup2 (input_file, STDIN_FILENO) == ERROR_VALUE) {perror("dup2"); return(ERROR_VALUE);}

        /*Get arguments from file*/
        if ((arguments_file = open (argv[2], O_RDONLY, S_IRWXU)) == ERROR_VALUE) {perror("error opening"); return(ERROR_VALUE);}

        /*Learn size of file. Create a big enough array and store everything*/
        if ((input_size = lseek (arguments_file, 0, SEEK_END)) == ERROR_VALUE) {perror("lseek"); return(ERROR_VALUE);}
        if ((lseek (arguments_file, 0, SEEK_SET)) == ERROR_VALUE) {perror("lseek"); return(ERROR_VALUE);}

        if ((buffer = (char*) malloc (input_size + 1)) == NULL) {perror("memory"); return(ERROR_VALUE);}
        num_arguments = get_arguments (arguments_file, buffer);
        if (num_arguments == ERROR_VALUE) {return(ERROR_VALUE);}

        /*Store arguments into a vector to pass in program execution*/
        if ((args_prog = (char**) malloc ((num_arguments + 2)*sizeof(char*))) == NULL) {perror("memory"); return(ERROR_VALUE);}
        store_arguments (args_prog, num_arguments, buffer, name_prog, name_length);

        execv (name_prog, args_prog);
        perror("Error trying to run program");
        return(0);
    }
    free(name_prog);

    /*Third child, P3*/
    pid2 = fork();
    if (pid2 == ERROR_VALUE) {perror("fork"); return(ERROR_VALUE);}
    if (!pid2) {
        if (dup2(fd[0], STDIN_FILENO) == ERROR_VALUE) {perror("dup2"); return(ERROR_VALUE);}
        if (close (fd[0]) == ERROR_VALUE) {perror("close"); return(ERROR_VALUE);} if (close (fd[1]) == ERROR_VALUE) {perror("close"); return(ERROR_VALUE);}
        execl("./p4diff", "p4diff", argv[4], NULL);
        perror("Error trying to find byte differences");
    }

    if (set_alarm(&my_alarm, argv[5]) == ERROR_VALUE) {perror("alarm"); return(ERROR_VALUE);}

    //Wait for P2/P3 to end. Alarm interrupts P2, signals main process to terminate P2
    //Bad memory access of P2 signals main process to penalize program
    if (waitpid(pid1, &status, 0) == ERROR_VALUE && errno == EINTR) {
        if (kill(pid1, SIGKILL) == ERROR_VALUE) {perror("kill"); return(ERROR_VALUE);}
        my_alarm.it_interval.tv_sec = 0;
        my_alarm.it_value.tv_sec = 0;
        prog_grades.time = -100;
    }
    if (WIFSIGNALED (status)) {
        temp = WTERMSIG(status);
        if (temp == SIGSEGV || temp == SIGABRT || temp == SIGBUS) {
            prog_grades.seg_fault = -15;
        }
    }
    if (close(fd[1]) == ERROR_VALUE) {perror("close"); return (ERROR_VALUE);}

    if (waitpid(pid2, &status, 0) == ERROR_VALUE) {perror("waitpid"); return(ERROR_VALUE);}
    prog_grades.output = status / 256;

    print_grades (prog_grades);

    return(0);
}

//Scans GCC output text file for warnings/errors
int scan_compiler_output (grades* prog_grades, char* program_name, unsigned long int name_length) {
    int fd_compiler;
    char tmp;
    int read_bytes;
    char compiler_output[WORD_SIZE] = {'\0'};

    fd_compiler = open (program_name, O_RDONLY, S_IRWXU);
    if (fd_compiler == ERROR_VALUE) {perror("Open1"); return(ERROR_VALUE);}

    while (1) {
        read_bytes = my_read (fd_compiler, &tmp, 1);
        if (read_bytes == ERROR_VALUE) {perror ("read"); return(ERROR_VALUE);}
        if (!read_bytes) {break;}

        //Skip lines without formatted text
        if (tmp == ' ') {
            while (tmp != '\n') {
                if (my_read (fd_compiler, &tmp, 1) == ERROR_VALUE) {perror("read"); return(ERROR_VALUE);}
            }
            continue;
        }

        /*Since text is formatted, we can use this to look for warnings/errors. Adjust file seeker
        beyond the standard text and read, check for warnings/errors*/
        if (lseek (fd_compiler, (off_t) name_length, SEEK_CUR) == ERROR_VALUE) {perror("lseek"); return(ERROR_VALUE);}
        while (1) {
            if (my_read (fd_compiler, &tmp, 1) == ERROR_VALUE) {perror("read"); return(ERROR_VALUE);}
            if ((tmp >= '0' && tmp <= '9') || tmp == ':') {
                continue;
            }
            break;
        }

        //Read the text that matters to see if there's warnings/errors
        if (my_read (fd_compiler, compiler_output, WORD_SIZE) == ERROR_VALUE) {perror("read"); return(ERROR_VALUE);}
        if (strstr(compiler_output, "error:") != NULL) {
            prog_grades->error = -100;
            break;
        }
        if (strstr(compiler_output, "warning:") != NULL) {
            prog_grades->warning -= 5;
        }

        //After checking for errors/warnings on a line, go to the next one
        while (tmp != '\n') {
            if (my_read (fd_compiler, &tmp, 1) == ERROR_VALUE) {perror("error"); return(ERROR_VALUE);}
        } 
    }
    if (close(fd_compiler) == ERROR_VALUE) {perror("close"); return(ERROR_VALUE);}

    return(0);
}

//Stores arguments for program execution from file. Returns amount of arguments on success
int get_arguments (int fd, char* buf) {
    int i = 0;
    int num_arguments;
    int read_bytes;

    while (1) {
        read_bytes = my_read (fd, &buf[i], 1);
        if (read_bytes == ERROR_VALUE) {perror("read"); return(ERROR_VALUE);}
        if (!read_bytes) {break;}

        if (buf[i] == ' ') {
            buf[i] = '\0';
            num_arguments++;
        }
        i++;
    }
    if (i) {
        num_arguments++;
        if (buf[i - 1] == '\n') {
            buf[i - 1] = '\0';
        }
        else {
            buf[i] = '\0';
        }
    }

    return(num_arguments);
}

//Stores arguments into a vector
void store_arguments (char** all_args, int num_args, char* buf, char* program_name, unsigned long int name_length) {
    int i;
    int prv_arg_length = 0;
    int temp = 0;

    program_name[name_length - 2] = '\0';
    all_args[0] = program_name;
    all_args[num_args + 1] = NULL;
    for (i = 1; i < num_args + 1; i++) {
        all_args[i] = &buf[temp];
        prv_arg_length = (int) strlen(&buf[temp]);
        temp += (prv_arg_length + 1);
    }
    
    return;
}

//Sets an alarm for program to end. Timer specified by user during program execution
int set_alarm (struct itimerval* my_alarm, char* timer) {
        
    my_alarm->it_value.tv_sec = atoi(timer); 
    my_alarm->it_value.tv_usec = 0;
    my_alarm->it_interval.tv_sec = atoi(timer);
    my_alarm->it_interval.tv_usec= 0;
    if (setitimer(ITIMER_REAL, my_alarm, NULL) == ERROR_VALUE) {perror("Alarm error"); return(ERROR_VALUE);}

    return(0);
}

//Prints out all partial grades and total score
void print_grades (grades prog_grades) {

    (prog_grades.error == -100) ? printf("\nCompilation: %d\n", prog_grades.error) : printf("\nCompilation: %d\n", prog_grades.warning);
    printf("\nTermination: %d\n", prog_grades.time);
    printf("\nOutput: %d\n", prog_grades.output);
    printf("\nMemory access: %d\n", prog_grades.seg_fault);
    printf("\nScore: %d\n", (int) fmax (0, prog_grades.warning + prog_grades.time + prog_grades.output + prog_grades.seg_fault));

    return;
}

//Initializes grade values to 0
void init_grades (grades* prog_grades) {

    prog_grades->error = 0;
    prog_grades->warning = 0;
    prog_grades->time = 0;
    prog_grades->seg_fault = 0;
    prog_grades->output = 0;

    return;
}

//Basic signal handling function to interrupt waitpid and catch alarm signal
static void myhandler (int sig) {}

//Function to read bytes, makes sure all bytes have been properly read
int my_read (int fd, void* buffer, int num_bytes) {
    int curr_bytes;
    int total_bytes = 0;
    int asked_bytes = num_bytes;

    while (1) {
        curr_bytes = read (fd,  &((char*)buffer)[total_bytes], num_bytes);
        if (curr_bytes == ERROR_VALUE) {
            return(ERROR_VALUE);
        }
        total_bytes += curr_bytes;
        num_bytes -= curr_bytes;
        if (total_bytes == asked_bytes || curr_bytes == 0) {
            return(total_bytes);
        }
    }

    return(total_bytes);
}