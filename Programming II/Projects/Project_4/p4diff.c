/*Program that compares two files byte by byte and
calculates the similarity percentage*/
#include<stdio.h>
#include<unistd.h>
#include<fcntl.h>
#include<string.h>
#include<stdlib.h>
#include<math.h>
#include<errno.h>
#define MEMORY_BLOCK 64
#define ERROR_VALUE -1

int my_read (int fd, void* buffer, int num_bytes);

int main (int argc, char* argv[]) {
    char* pipe_buffer;
    char* test_buffer;
    int i;
    int fd;
    int pipe_bytes;
    int test_bytes;
    int end_program = 0;
    int program_total_bytes = 0;
    int end_test = 0;
    int test_total_bytes = 0;
    int equal_bytes = 0;

    if ((pipe_buffer = (char*) malloc (MEMORY_BLOCK)) == NULL) {perror("memory"); return(ERROR_VALUE);}
    if ((test_buffer = (char*) malloc (MEMORY_BLOCK)) == NULL) {perror("memory"); return(ERROR_VALUE);}
    if ((fd = open(argv[1], O_RDONLY, S_IRWXU)) == ERROR_VALUE) {perror("open"); return(ERROR_VALUE);}

    while (1) {
        //Read from pipe in which the program to be graded outputs
        pipe_bytes = my_read (STDIN_FILENO, pipe_buffer, MEMORY_BLOCK);
        if (pipe_bytes == ERROR_VALUE) {perror("read"); return(ERROR_VALUE);}
        program_total_bytes += pipe_bytes;
        if (!pipe_bytes) {
            end_program = 1;
        }
        /*Clear buffer from previous contents if less than 64 bytes were left and read
        onto buffer, for an accurate byte comparison*/
        if (pipe_bytes < MEMORY_BLOCK) {
            for (i = pipe_bytes; i < MEMORY_BLOCK; i++) {
                pipe_buffer[i] = '\0';
            }
        }

        //Read from test output file
        test_bytes = my_read (fd, test_buffer, MEMORY_BLOCK);
        if (test_bytes == ERROR_VALUE) {perror("read"); return(ERROR_VALUE);}
        test_total_bytes += test_bytes;
        if (!test_bytes) {
            end_test = 1;
        }
        //Same process as before
        if (test_bytes < MEMORY_BLOCK) {
            for (i = test_bytes; i < MEMORY_BLOCK; i++) {
                test_buffer[i] = '\0';
            }
        }

        /*Byte comparison. Exit loop if we've reached EOF in both
        outputs*/
        for (i = 0; i < fmax(test_bytes, pipe_bytes); i++) {
            if (end_test && end_program) {break;} 
            if (pipe_buffer[i] == test_buffer[i]) {
                equal_bytes++;
            }
        }
        if (end_program && end_test) {break;}
    }

    free(pipe_buffer);
    free(test_buffer);
    if (!program_total_bytes && !test_total_bytes) {
        return(100);
    }
    return((equal_bytes*100)/(int) fmax(test_total_bytes, program_total_bytes));
}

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