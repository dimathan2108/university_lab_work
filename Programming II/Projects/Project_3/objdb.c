#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
#include<string.h>
#include<errno.h>
#include"objdb.h"
#include<stdlib.h>

/*Function to read bytes, makes sure all bytes have been properly read*/
int my_read (int fd, void* buffer, int num_bytes) {
    int curr_bytes;
    int total_bytes = 0;
    int asked_bytes = num_bytes;

    while (1) {
        curr_bytes = read (fd,  &((char*)buffer)[total_bytes], num_bytes);
        if (curr_bytes == -1) {
            return(-1);
        }
        total_bytes += curr_bytes;
        num_bytes -= curr_bytes;
        if (total_bytes == asked_bytes || curr_bytes == 0) {
            return(total_bytes);
        }
    }

    return(total_bytes);
}

/*Function to write bytes, makes sure all bytes have been properly written*/
int my_write (int fd, void* buffer, int num_bytes) {
    int curr_bytes;
    int total_bytes = 0;
    int asked_bytes = num_bytes;

    while (1) {
        curr_bytes = write (fd, &((char*)buffer)[total_bytes], num_bytes);
        if (curr_bytes == -1) {
            return(-1);
        }
        total_bytes += curr_bytes;
        num_bytes -= curr_bytes;
        if (total_bytes == asked_bytes) {
            return(total_bytes);
        }
    }

    return(0);
}

/*Opens db file (or creates it). 0 for success, 1 if db file cannot be opened, 2 if file exists but is not a database, 42 for critical failure*/
int open_db (char *file_name, db_file* my_file) {
    int temp_descriptor;
    int function_value;
    int check_code = 0;
    unsigned long int name_length;

    if (my_file->check_open) {
        function_value = close_db (my_file);
        if (function_value == 42) {
            return(42);
        }
    }

    errno = 0;
    temp_descriptor = open (file_name, O_RDWR, S_IRWXU);
    if (temp_descriptor == -1 && errno != ENOENT) {
        return (1);
    }

    /*If file does not exist, create it and encode it. Else, check the file to see if it's a db*/
    if (errno == ENOENT) {
        temp_descriptor = open (file_name, O_RDWR | O_CREAT, S_IRWXU);
        if (temp_descriptor == -1) {
            return(1);
        }
        if (my_write (temp_descriptor, &(my_file->db_code), SIZE_DB_CODE) == -1) {
            return(42);
        }
    }
    else {
        if (my_read (temp_descriptor, &check_code, SIZE_DB_CODE) == -1) {
            return(42);
        }
        if (check_code != my_file->db_code) {
            return(2);
        }
    }

    /*Read number of currently stored objects in db file every time we open it and store it*/
    function_value = my_read (temp_descriptor, &(my_file->num_all_obj), META_DATA_NUM_BYTES);
    if (function_value == -1) {
        return(42);
    }
    if (!function_value) {
        if (my_write (temp_descriptor, &(my_file->num_all_obj), META_DATA_NUM_BYTES) == -1) {
            return(42);
        }
    }

    name_length = strlen (file_name);
    name_length++;
    my_file->curr_name = (char*) malloc (name_length);
    if (my_file->curr_name == NULL) {
        return(42);
    }
    strcpy(my_file->curr_name, file_name);
    my_file->curr_file = temp_descriptor;
    my_file->check_open = 1;
    return(0);
}

/*Adds a file's contents to database file. 0 for success, 1 if file with contents doesn't exist,
2 if given object name for contents matches a name in database file, 42 for critical failure*/
int import_file (db_file* my_file, char* file_name, char* obj_name) {
    unsigned long int name_length;
    int curr_bytes;
    char* move_contents;
    char* tmp_find_function;
    int size_obj = 0;
    int temp_descriptor;
    unsigned long int total_bytes = 0;
    int function_value;

    temp_descriptor = open (file_name, O_RDONLY, S_IRWXU);
    if (temp_descriptor == -1) {
        return(1);
    }

    function_value = find_obj (my_file, obj_name, &tmp_find_function, &size_obj, 0);
    if (!function_value) {
        free (tmp_find_function);
        free (my_file->matching_obj);
        return(2);
    }
    else if (function_value == 1) {
        clear_obj_memory (my_file);
    }
    else if (function_value == 42) {
        return(42);
    }

    /*Reach EOF before adding new objects*/
    if (lseek (my_file->curr_file, (off_t) 0, SEEK_END) == -1) {
        return(42);
    }

    /*Write object name length and name itself onto db file*/
    name_length = strlen(obj_name);
    name_length++;
    if (my_write (my_file->curr_file, &name_length, META_DATA_NUM_BYTES) == -1) {
        return(42);
    }
    if (my_write (my_file->curr_file, obj_name, name_length) == -1) {
        return(42);
    }

    /*Determine imported file's size and write it in db file*/
    function_value = lseek (temp_descriptor, (off_t) 0, SEEK_END);
    if (function_value == -1) {
        return(42);
    }
    total_bytes = function_value;
    if (lseek (temp_descriptor, (off_t) 0, SEEK_SET) == -1) {
        return(42);
    }
    if (my_write (my_file->curr_file, &total_bytes, META_DATA_NUM_BYTES) == -1) {
        return(42);
    }

    /*Finally, write the contents in db*/
    move_contents = (char*) malloc (MEMORY_BLOCK);
    if (move_contents == NULL) {
        return(42);
    }
    while (1) {
        curr_bytes = my_read (temp_descriptor, move_contents, MEMORY_BLOCK);
        if (curr_bytes == -1) {
            return(42);
        }
        if (curr_bytes == 0) {
            break;
        }
        if (my_write (my_file->curr_file, move_contents, curr_bytes) == -1) {
            return(42);
        }
    }

    if (adjust_obj_num (my_file, 1) == 42) {
        return(42);
    }
    if (close(temp_descriptor) == -1) {
        return(42);
    }
    free (move_contents);
    return(0);
}

/*Locates object name. Returns 0 if succesful, 1 if EOF is reached, 42 for critical failure*/
int basic_find (db_file* my_file, char** return_name, int* size_obj) {
    int name_size;
    int read_bytes;

    read_bytes = my_read (my_file->curr_file, &name_size, META_DATA_NUM_BYTES);
    if (read_bytes == -1) {
        return (42);
    }
    if (!read_bytes) {
        return (1);
    }

    *return_name = (char*) malloc (name_size);
    if (*return_name == NULL) {
        return(42);
    }

    if (my_read (my_file->curr_file, *return_name, name_size) == -1) {
        return(42);
    }

    if (my_read (my_file->curr_file, size_obj, META_DATA_NUM_BYTES) == -1) {
        return(42);
    }

    return(0);
}

/*Decides if object name in db matches user-input name. Has parameter for checking either substring or exact name
match. 0 for an exact match, 1 for EOF (signifies no name match when looking for exact match), 42 for critical failure*/
int find_obj (db_file* my_file, char* given_name, char** return_name, int* size_obj, int if_substring) {
    int tmp_size_obj;
    int function_value;

    if (lseek (my_file->curr_file, (off_t) SIZE_DB_CODE + META_DATA_NUM_BYTES, SEEK_SET) == -1) {
        return(42);                    
    }
    my_file->matching_obj = (char**) malloc (my_file->num_all_obj*sizeof(char*));
    if (my_file->matching_obj == NULL) {
        return(42);
    }
    while (1) {
        function_value = basic_find (my_file, return_name, &tmp_size_obj);
        /*EOF*/
        if (function_value == 1) {
            return(1);
        }

        *size_obj = tmp_size_obj;
        if (lseek (my_file->curr_file, (off_t) *size_obj, SEEK_CUR) == -1) {
            return(42);
        }

        if (!strcmp (given_name, "*")) {
            my_file->matching_obj[my_file->num_matched_obj] = *return_name;
            my_file->num_matched_obj++;
        }
        else {
            if (if_substring && strstr (*return_name, given_name) != NULL) {
                my_file->matching_obj[my_file->num_matched_obj] = *return_name;
                my_file->num_matched_obj++;
                continue;
            }
            else if (!if_substring && !strcmp(*return_name, given_name)) {
                return(0);
            }
            free(*return_name);
        }
    }

    return(2);
}

/*Exports an object's contents into a new file.0 for success, 1 if new file cannot 
be created or exists, 2 if object wasn't found in db file*/
int export_obj (db_file* my_file, char* file_name, char* obj_name) {
    int function_value;
    int curr_bytes;
    int total_bytes = 0;
    char* move_contents;
    char* tmp_name;
    int size_obj;
    int temp_descriptor;

    temp_descriptor = open (file_name, O_RDWR | O_CREAT | O_EXCL, S_IRWXU);
    if (temp_descriptor == -1) {
        return(1);
    }

    function_value = find_obj (my_file, obj_name, &tmp_name, &size_obj, 0);
    if (!function_value) {
        clear_obj_memory (my_file);
        free (tmp_name);
    }
    else if (function_value == 1) {
        clear_obj_memory (my_file);
        if (unlink (file_name) == -1) {
            return(42);
        }
        if (close (temp_descriptor) == -1) {
            return(42);
        }
        return (2);
    }
    else if (function_value == 42) {
        return(42);
    }

    /*Find function above moves file position to the end of a
    stored object to prepare for next call, even if it found
    the object. Moving file position accordingly to read the
    object's contents*/
    if (lseek (my_file->curr_file, (off_t) -size_obj, SEEK_CUR) == -1) {
        return(42);
    } 

    move_contents = (char*) malloc (MEMORY_BLOCK);
    if (move_contents == NULL) {
        return(42);
    }
    if (size_obj > MEMORY_BLOCK) {
        do {
            curr_bytes = my_read (my_file->curr_file, move_contents, MEMORY_BLOCK);
            if (curr_bytes == -1) {
                return(42);
            }
            function_value = my_write (temp_descriptor, move_contents, curr_bytes);
            total_bytes += curr_bytes;
            if (function_value == -1) {
                return(42);
            }
        } while (total_bytes < size_obj);
    }
    else {
        if (my_read (my_file->curr_file, move_contents, size_obj) == -1) {
            return(42);
        }
        if (my_write (temp_descriptor, move_contents, size_obj) == -1) {
            return(42);
        }
    }

    if (ftruncate (temp_descriptor, size_obj) == -1) {
        return(42);
    }
    if (close (temp_descriptor) == -1) {
        return(42);
    }

    free (move_contents);
    return(0);
}

/*Deletes an object from db file.0 if succesful, 1 if object doesn't exist in db*/
int delete_obj (db_file* my_file, char* obj_name) {
    int function_value;
    int read_bytes;
    int temp;
    int written_bytes;
    int total_bytes = 0;
    char* move_contents;
    int size_obj;
    unsigned long int tmp_name_size;
    char* tmp_name;
    int tmp_obj_size;
    int tmp_descriptor;
    int num_written = 0;
    
    function_value = find_obj (my_file, obj_name, &tmp_name, &size_obj, 0);
    if (!function_value) {
        clear_obj_memory (my_file);
    }
    else if (function_value == 1) {
        clear_obj_memory (my_file);
        return (1);
    }
    else if (function_value == 42) {
        return(42);
    }

    /*Determine total amount of bytes allocated to store the soon to be deleted
    object's information*/
    tmp_name_size = strlen (tmp_name);
    tmp_name_size++;
    free (tmp_name);
    total_bytes = META_DATA_NUM_BYTES + tmp_name_size + META_DATA_NUM_BYTES + size_obj;

    /*Using second descriptor to facilitate the copying of objects,
    this descriptor will be used to exclusively overwrite db contents,
    while the descriptor stored in struct will be used to read db
    contents*/
    tmp_descriptor = open (my_file->curr_name, O_RDWR, S_IRWXU);
    if (tmp_descriptor == -1) {
        return(42);
    }

    /*If object is last in db file, just need to truncate file down to size*/
    function_value = my_read (my_file->curr_file, &temp, 1);
    if (function_value == -1) {
        return(42);
    }
    if (!function_value) {
        if (del_clean_up (my_file, tmp_descriptor, total_bytes) == 42) {
            return(42);
        }
        if (close (tmp_descriptor) == -1) {
            return(42);
        }
        return(0);
    }

    /*Adjust file positions*/
    if (del_file_pos (my_file, tmp_descriptor, total_bytes) == 42) {
        return(42);
    }

    move_contents = (char*) malloc (MEMORY_BLOCK);
    if (move_contents == NULL) {
        return(42);
    }
    while (1) {
        /*First read meta-data of next object in db and store it*/
        function_value = del_read_obj_info (my_file, &tmp_name, &tmp_name_size, &tmp_obj_size);
        if (function_value == 1) {
            break;
        }
        if (function_value == 42) {
            return(42);
        }
        /*If object's contents don't fit in the buffer, need to loop system calls.
        Overwrite previous object's info with next object*/
        if (tmp_obj_size < MEMORY_BLOCK) {
            if (my_read (my_file->curr_file, move_contents, tmp_obj_size) == -1) {
                return(42);
            }
            if (del_write_obj_info (my_file, tmp_descriptor, &tmp_name, &tmp_name_size, &tmp_obj_size) == 42) {
                return(42);
            }
            if (my_write (tmp_descriptor, move_contents, tmp_obj_size) == -1) {
                return(42);
            }
        }
        else {
            read_bytes = my_read (my_file->curr_file, move_contents, MEMORY_BLOCK);
            if (read_bytes == -1) {
                return(42);
            }
            function_value = del_write_obj_info (my_file, tmp_descriptor, &tmp_name, &tmp_name_size, &tmp_obj_size);
            if (function_value == 42) {
                return(42);
            }
            while (1) {
                num_written = read_bytes;
                written_bytes = my_write (tmp_descriptor, move_contents, num_written);
                tmp_obj_size -= num_written;
                if (written_bytes == -1) {
                    return(42);
                }
                if (tmp_obj_size == 0) {
                    break;
                }
                if (tmp_obj_size <= MEMORY_BLOCK) {
                    read_bytes = my_read (my_file->curr_file, move_contents, tmp_obj_size);
                    if (read_bytes == -1) {
                        return(42);
                    }
                }
                else {
                    read_bytes = my_read (my_file->curr_file, move_contents, MEMORY_BLOCK);
                    if (read_bytes == -1) {
                        return(42);
                    }
                }
            }
        }
    }

    /*Truncate file down to size and adjust db data*/
    if (del_clean_up (my_file, tmp_descriptor, total_bytes) == 42) {
        return(42);
    }
    
    if (close (tmp_descriptor) == -1) {
        return(42);
    }
    free (move_contents);
    return(0);
}

/*Initialize file positions of the two descriptors in delete function accordingly. 42 for
critical failure*/
int del_file_pos (db_file* my_file, int second_descriptor, int obj_size) {
    int file_pos;

    /*Set 1st descriptor file pos to soon to be deleted object start*/
    file_pos = lseek (my_file->curr_file, (off_t) -(obj_size + 1), SEEK_CUR);
    if (file_pos == -1) {
        return(42);
    }
    
    /*Store above file position into 2nd descriptor*/
    if (lseek (second_descriptor, (off_t) file_pos, SEEK_SET) == -1) {
        return(42);
    }
    
    /*Bring 1st descriptor back to where it was*/
    if (lseek (my_file->curr_file, (off_t) obj_size, SEEK_CUR) == -1) {
        return(42);
    }

    return(0);
}

/*Basic reading meta data function for deleting an object. 0 if succesful, 1 if EOF is reached,
42 for critical failure*/
int del_read_obj_info (db_file* my_file, char** obj_name, long unsigned int* name_size, int* obj_size) {
    int read_bytes;

    read_bytes = my_read (my_file->curr_file, name_size, META_DATA_NUM_BYTES);
    if (read_bytes == -1) {
        return(42);
    }
    if (read_bytes == 0) {
        return(1);
    }

    *obj_name = (char*) malloc (*name_size);
    if (*obj_name == NULL) {
        return(42);
    }

    if (my_read (my_file->curr_file, *obj_name, *name_size) == -1) {
        return(42);
    }

    if (my_read (my_file->curr_file, obj_size, META_DATA_NUM_BYTES) == -1) {
        return(42);
    }

    return(0);
}

/*Basic writing meta data function for deleting an object. 0 if succesful, 42 for critical failure*/
int del_write_obj_info (db_file* my_file, int second_descriptor, char** obj_name, long unsigned int* name_size, int* obj_size) {

    if (my_write (second_descriptor, name_size, META_DATA_NUM_BYTES) == -1) {
        return(42);
    }

    if (my_write (second_descriptor, *obj_name, *name_size) == -1) {
        return(42);
    }
    free (*obj_name);

    if (my_write (second_descriptor, obj_size, META_DATA_NUM_BYTES) == -1) {
        return(42);
    }

    return(0);
}

/*Truncates file down to size after deleting an object from db file. 0 for success, 42 for critical failure*/
int truncate_file (db_file* my_file, int second_descriptor, int obj_size) {
    int file_size;

    file_size = lseek (my_file->curr_file, (off_t) 0, SEEK_END);
    if (file_size == -1) {
        return(42);
    }

    if (ftruncate (second_descriptor, (file_size - obj_size)) == -1) {
        return(42);
    }

    return(0);
}

/*Adjusts meta data in db file regarding number of objects, used
when adding or deleting an object from db file. 42 for critical failure*/
int adjust_obj_num (db_file* my_file, int plus_minus) {

    if (plus_minus) {
        my_file->num_all_obj++;
    }
    else {
        my_file->num_all_obj--;
    }

    if (lseek (my_file->curr_file, (off_t) SIZE_DB_CODE, SEEK_SET) == -1) {
        return(42);
    }
    if (my_write (my_file->curr_file, &(my_file->num_all_obj), META_DATA_NUM_BYTES) == -1) {
        return(42);
    }

    return(0);
}

/*Truncate file and adjust proper data after deleting an object*/
int del_clean_up (db_file* my_file, int second_descriptor, int obj_size) {

    if (truncate_file (my_file, second_descriptor, obj_size) == 42) {
        return(42);
    }
    if (adjust_obj_num (my_file, 0) == 42) {
        return(42);
    }

    return(0);
}

/*Clears allocated memory for object names during name search function*/
void clear_obj_memory (db_file* my_file) {
    int i;

    for (i = 0; i < my_file->num_matched_obj; i++) {
        free (my_file->matching_obj[i]);
    }
    free (my_file->matching_obj);
    my_file->num_matched_obj = 0;

    return;
}

/*Closes database file. 0 for success, 42 for critical failure*/
int close_db (db_file* my_file) {

    if (close (my_file->curr_file) == -1) {
        return(42);
    }
    my_file->check_open = 0;
    free (my_file->curr_name);

    return(0);
}

void clear_buffer (void) {
    char buf;

    while ((buf = getchar()) != '\n');

    return;
}
