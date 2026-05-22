#ifndef _OBJDB_H
#define _OBJDB_H

#define SIZE_DB_CODE 3
#define MY_DB_CODE 0xff2108
#define META_DATA_NUM_BYTES 4
#define MEMORY_BLOCK 512

typedef struct {
    int curr_file;
    int db_code;
    int check_open;
    char* curr_name;
    /*Variables needed for search function*/
    char** matching_obj;
    int num_all_obj;
    int num_matched_obj;
} db_file;

extern int open_db (char *file_name, db_file* my_file);
extern int close_db (db_file* my_file);
extern int import_file (db_file* my_file, char* file_name, char* obj_name);
extern int basic_find (db_file* my_file, char** return_name, int* size_obj);
extern int find_obj (db_file* my_file, char* given_name, char** return_name, int* size_obj, int if_substring);
extern int export_obj (db_file* my_file, char* file_name, char* obj_name);
extern int delete_obj (db_file* my_file, char* obj_name);
extern int del_file_pos (db_file* my_file, int second_descriptor, int obj_size);
extern int del_read_obj_info (db_file* my_file, char** obj_name, long unsigned int* name_size, int* obj_size);
extern int del_write_obj_info (db_file* my_file, int second_descriptor, char** obj_name, long unsigned int* name_size, int* obj_size);
extern int truncate_file (db_file* my_file, int second_descriptor, int obj_size);
extern int adjust_obj_num (db_file* my_file, int plus_minus);
extern int del_clean_up (db_file* my_file, int second_descriptor, int obj_size);
extern void clear_obj_memory (db_file* my_file);
extern void clear_buffer (void);
extern int my_read (int fd, void* buffer, int num_bytes);
extern int my_write (int fd, void* buffer, int num_bytes);

#endif