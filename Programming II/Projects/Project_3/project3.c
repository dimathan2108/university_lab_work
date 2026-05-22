/* AEM: 03452
ONOMATEPWNYMO: ATHANASIOU DIMITRIS
Creates a file database of digital objects. Can import/export/delete objects and
find/print any object that the user asks for.
*/

#include<stdio.h>
#include<stdlib.h>
#include"objdb.h"
#include<fcntl.h>
#include<unistd.h>
#include<string.h>

int main (int argc, char* argv[]) {
    char menu_choice;
    char *file_name;
    db_file my_file;
    int function_value;
    char* obj_name;
    char* returned_name;
    int size_obj;
    int i;

    my_file.db_code = MY_DB_CODE;
    my_file.check_open = 0;
    my_file.num_all_obj = 0;
    my_file.num_matched_obj = 0;

    while (1) {
        scanf(" %c", &menu_choice);
        if (menu_choice != 'o' && menu_choice != 'i' && menu_choice != 'f' && menu_choice != 'e' && menu_choice != 'd' && menu_choice != 'c' && menu_choice != 'q') {
            fprintf(stderr, "\nInvalid command.\n");
            clear_buffer();
        }
        else if (menu_choice == 'o') {
            scanf(" %ms", &file_name);
            function_value = open_db (file_name, &my_file);
            if (function_value == 1) {
                fprintf(stderr, "\nError opening %s.\n", file_name);
            }
            else if (function_value == 2) {
                fprintf(stderr, "\nInvalid db file %s.\n", file_name);
            }
            else if (function_value == 42) {
                perror("\nError ");
                return(42);
            }
            free (file_name);
        }
        else if (menu_choice == 'i') {
            scanf(" %ms %ms", &file_name, &obj_name);
            if (!my_file.check_open) {
                fprintf(stderr, "\nNo open db file.\n");
            }
            else {
                function_value = import_file (&my_file, file_name, obj_name);
                if (function_value == 1) {
                    fprintf(stderr, "\nFile %s not found.\n", file_name);
                }
                else if (function_value == 2) {
                    fprintf(stderr, "\nObject %s already in db.\n", obj_name);
                }
                else if (function_value == 42) {
                    perror("\nError ");
                    return(42);
                }
            }
            free (obj_name);
            free (file_name);
        }
        else if (menu_choice == 'f') {
            scanf(" %ms", &obj_name);
            if (!my_file.check_open) {
                fprintf(stderr, "\nNo open db file.\n");
            }
            else {
                printf("\n##\n");
                function_value = find_obj (&my_file, obj_name, &returned_name, &size_obj, 1);
                if (function_value == 1) {
                    for (i = 0; i < my_file.num_matched_obj; i++) {
                        printf("%s\n", my_file.matching_obj[i]);
                        free (my_file.matching_obj[i]);
                    }
                    free (my_file.matching_obj);
                    my_file.num_matched_obj = 0;
                }
                else if (function_value == 42) {
                    perror ("\nError ");
                    return(42);
                }
            }
            free (obj_name);
        }
        else if (menu_choice == 'e') {
            scanf(" %ms %ms", &obj_name, &file_name);
            if (!my_file.check_open) {
                fprintf(stderr, "\nNo open db file.\n");
            }
            else {
                function_value = export_obj (&my_file, file_name, obj_name);
                if (function_value == 1) {
                    fprintf(stderr, "\nCannot open file %s.\n", file_name);
                }
                else if (function_value == 2) {
                    fprintf(stderr, "\nObject %s not in db.\n", obj_name);
                }
            }
            free (file_name);
            free (obj_name);
        }
        else if (menu_choice == 'd') {
            scanf(" %ms", &obj_name);
            if (!my_file.check_open) {
                fprintf(stderr, "\nNo open db file.\n");
            }
            else {
                function_value = delete_obj (&my_file, obj_name);
                if (function_value == 1) {
                    fprintf(stderr, "\nObject %s not in db.\n", obj_name);
                }
                else if (function_value == 42) {
                    perror ("\nError ");
                    return(42);
                }
            }
            free (obj_name);
        }
        else if (menu_choice == 'c') {
            if (!my_file.check_open) {
                fprintf(stderr, "\nNo open db file.\n");
            }
            else {
                if (close_db (&my_file) == 42) {
                    return(42);
                }
            }
        }
        else if (menu_choice == 'q') {
            if (my_file.check_open) {
                if (close_db (&my_file) == 42) {
                    return(42);
                }
            }
            return(0);
        }
    }

    return(0);
}


