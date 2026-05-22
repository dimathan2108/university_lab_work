/* ONOMATEPWNYMO: DIMITRIS ATHANASIOU
   AEM: 03452
 */
/*Data base for university students' information using dynamically allocated memory to resize database
during addition or removal of students' data from it (exact size change decided by user-given arguments)*/
#include"project1.h"
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<string.h>
#include<stdlib.h>

typedef struct {
  char name1[NAMESIZE];
  char name2[NAMESIZE];
} name;

typedef struct {
  unsigned long int student_AEM;
  name student_name;
  unsigned short int courses_due;
} entry;

typedef struct {
  entry** entries;
  int size;
  /*For tidier code since we use a pointer to this struct in every function, we can store
  various related values here for convenience*/
  int valid_entries;
  int sorted;
  unsigned long int comparisons;
} database_student;

void init_database (database_student* database_ptr, int array_size);
void clear_input_stream (void);
int name_trimming_and_capitals (char* name_string1, char* name_string2, char final_name1[], char final_name2[]);
int linear_basic_find (database_student* database_ptr, unsigned long int aem);
int binary_basic_find (database_student* database_ptr, unsigned long int aem); 
int find_student (database_student* database_ptr, unsigned long int aem);
int add_student (database_student* database_ptr, unsigned long int aem, unsigned short int courses, char first_name[], char second_name[], int plus_minus);
int modify_student (database_student* database_ptr, unsigned long int aem, unsigned short int courses);
int remove_student (database_student* database_ptr, unsigned long int aem, int plus_minus);
void sort_database (database_student* database_ptr);
void print_student_info (database_student* database_ptr);
void clear_memory (database_student* database_ptr);

int main (int argc, char *argv[]) {
  char what_function;
  char scan_string[20];
  char *temp1_name1; /*Pointers for %ms dynamic memory scanf usage*/
  char *temp2_name2;
  char name1_student[NAMESIZE];
  char name2_student[NAMESIZE];
  unsigned long int AEM_entry;
  unsigned short int courses_entry;
  database_student entries_database;
  int pos_binary;
  int freed_memory_check = 0; /*Needed counter to remember if we freed memory before trying to quit program so we don't attempt a double - free on heap*/

  if (argc != 3) {
    return(42);
  }
  entries_database.entries = (entry**) malloc (atoi(argv[1])*sizeof(*(entries_database.entries)));
  if (entries_database.entries == NULL) {
    return(43);
  }
  init_database (&entries_database, atoi(argv[1]));
  
  sprintf(scan_string, " %%lu %%ms %%ms %%hu");
  while (1) {
    scanf(" %c", &what_function);
    /*Add student option*/
    if (what_function == 'a') {
      scanf(scan_string, &AEM_entry, &temp1_name1, &temp2_name2, &courses_entry);
      if (AEM_entry == 0 || courses_entry == 0) {
        clear_input_stream();
      }
      else {
        if(name_trimming_and_capitals(temp1_name1, temp2_name2, name1_student, name2_student)){
          printf("\nTrimmed name(s).\n");
        }
        if (!add_student(&entries_database, AEM_entry, courses_entry, name1_student, name2_student, atoi(argv[2]))) {
          freed_memory_check = 0;
          printf("\nA-OK %lu, %d %d\n", AEM_entry, entries_database.valid_entries, entries_database.size);
        }
        else {
          printf("\nA-NOK %lu, %d %d\n", AEM_entry, entries_database.valid_entries, entries_database.size);
        }
      }
    }
    /*Remove student option*/
    else if (what_function == 'r') {
      scanf(" %lu", &AEM_entry);
      if (!AEM_entry) {
        clear_input_stream();
      }
      else {
        if (!remove_student(&entries_database, AEM_entry, atoi(argv[2]))) {
          printf("\nR-OK %lu, %d %d\n", AEM_entry, entries_database.valid_entries, entries_database.size);
        }
        else {
          printf("\nR-NOK %lu, %d %d\n", AEM_entry, entries_database.valid_entries, entries_database.size);
        }
      }
    }
    /*Modify a students' information option*/
    else if (what_function == 'm') {
      scanf(" %lu %hu", &AEM_entry, &courses_entry);
      if (AEM_entry == 0 || courses_entry == 0) {
        clear_input_stream();
      }
      else {
        if (!modify_student(&entries_database, AEM_entry, courses_entry)) {
          printf("\nM-OK %lu\n", AEM_entry);
        }
        else {
          printf("\nM-NOK %lu\n", AEM_entry);
        }
      }
    }
    /*Find student in database option*/
    else if (what_function == 'f') {
      scanf(" %lu", &AEM_entry);
      if (!AEM_entry) {
        clear_input_stream();
      }
      else {
        if (!find_student(&entries_database, AEM_entry)) {
          if (!entries_database.sorted) {
            printf("\nF-OK %s %s %hu\n", entries_database.entries[entries_database.comparisons]->student_name.name1, entries_database.entries[entries_database.comparisons]->student_name.name2, entries_database.entries[entries_database.comparisons]->courses_due);
          }
          else {
            pos_binary = binary_basic_find(&entries_database, AEM_entry);
            printf("\nF-OK %s %s %hu\n", entries_database.entries[pos_binary]->student_name.name1, entries_database.entries[pos_binary]->student_name.name2, entries_database.entries[pos_binary]->courses_due);
          }
        }
        else {
          printf("\nF-NOK %lu\n", AEM_entry);
        }
        /*Print amount of comparisons in search function*/
        /*In a linear search, if we stop before end of loop, the value we have is the array cell. We
        stopped either because we found the matching entry or because we found a NULL spot. We add
        one to get the real value. If we stopped due to NULL spot, we don't need to add one, accounting
        for this in the search function itself during comparison calculation*/
        if (!entries_database.sorted && entries_database.comparisons != entries_database.size) {
           fprintf(stderr, "\n$%lu\n", entries_database.comparisons + 1);
        }
        else {
          fprintf(stderr, "\n$%lu\n", entries_database.comparisons);
        }
        entries_database.comparisons = 0;
      }
    }
    /*Sort database data option*/
    else if (what_function == 's') {
      sort_database(&entries_database);
      printf("\nS-OK\n");
      fprintf(stderr, "\n$%lu\n", entries_database.comparisons);
      entries_database.comparisons = 0;
    }
    /*Print database data option*/
    else if (what_function == 'p') {
      print_student_info(&entries_database);
    }
    /*Free memory allocated to students option*/
    else if (what_function == 'c') {
      clear_memory (&entries_database);
      entries_database.size = 0;
      entries_database.valid_entries = 0;
      printf("\nC-OK\n");
      freed_memory_check = 1;
    }
    /*Quit program*/
    else if (what_function == 'q') {
      if (freed_memory_check) {
      }
      else {
        clear_memory(&entries_database);
      }
      free(entries_database.entries);
      return(0);
    }
  }
	
	return 0;
}

/*Initializes the appropriate values in database*/
void init_database (database_student* database_ptr, int array_size) {
  int i;

  for (i = 0; i < array_size; i++) {
    database_ptr->entries[i] = NULL;
  }
  database_ptr->size = array_size;
  database_ptr->valid_entries = 0;
  database_ptr->sorted = 0;
  database_ptr->comparisons = 0;
  return;
}

/*For invalid inputs, clears buffer and prints message*/
void clear_input_stream (void) {
  char clear_buffer;

  while ((clear_buffer = getchar()) != '\n') {
  }
  printf("\nInvalid input.\n");
}

/*Manipulates name if needed (capitalization, trimming too long names). Returns 1 if trimming was done, 0 otherwise*/
int name_trimming_and_capitals (char* name_string1, char* name_string2, char final_name1[], char final_name2[]) {
  int i;
  int return_value = 0;

  strncpy(final_name1, name_string1, NAMESIZE);
  strncpy(final_name2, name_string2, NAMESIZE);
  /*If given string is a smaller name than NAMESIZE characters, strncpy function
  will place null character(s). If given string is equal/bigger, then a null character
  won't be placed and we know we have to trim the name based on below "if" condition*/
  if (final_name1[NAMESIZE - 1] != '\0' || final_name2[NAMESIZE - 1] != '\0') {
    return_value = 1;
  }
  final_name1[NAMESIZE - 1] = '\0';
  final_name2[NAMESIZE - 1] = '\0';
  free(name_string1);
  free(name_string2);

  for (i = 0; i < NAMESIZE; i++) {
    if (islower(final_name1[i])) {
      final_name1[i] = toupper(final_name1[i]);
    }
    if (islower(final_name2[i])) {
      final_name2[i] = toupper(final_name2[i]);
    }
  }

  if (return_value) {
    return(1);
  }
  return(0);
}

/*Basic linear database student search*/
int linear_basic_find (database_student* database_ptr, unsigned long int aem) {
  int i;

  for (i = 0;  (i < database_ptr->size) && (database_ptr->entries[i] != NULL) && (aem != database_ptr->entries[i]->student_AEM); i++);
  database_ptr->comparisons = i;
  /*A comparison wasn't made if loop ended because of NULL spot*/
  if (i < database_ptr->size && database_ptr->entries[i] == NULL) {
    database_ptr->comparisons--;
  }

  return(i);
}

/*Binary search for a sorted database*/
int binary_basic_find (database_student* database_ptr, unsigned long int aem) {
  int middle;
  int from = 0;
  int to = database_ptr->valid_entries - 1;

  while (from <= to) {
    middle = (from + to)/2;
    database_ptr->comparisons++;
    if (database_ptr->entries[middle]->student_AEM == aem) {
      return(middle);
    }
    else if (database_ptr->entries[middle]->student_AEM > aem) {
      to = middle - 1;
    }
    else {
      from = middle + 1;
    }
  }
  return(-1);
}

/*Result of search in database, 1 for failure, 0 for success*/
int find_student (database_student* database_ptr, unsigned long int aem) {
  int pos;

  if (database_ptr->sorted) {
    pos = binary_basic_find (database_ptr, aem);
    if (pos == -1) {
      /*We need an equivalent(to linear search) identifier to tell us if we didn't find
      our element in a filled array or array with NULL spots and return
      appropriate value to avoid segmentation fault*/
      if (database_ptr->valid_entries < database_ptr->size) {
        pos = database_ptr->valid_entries;
      }
      else {
        pos = database_ptr->size;
      }
    }
  }
  else {
    pos = linear_basic_find (database_ptr, aem);
  }

  /*Two scenarios: either we've searched the entirety of a filled array,
  reaching out of bounds, or we stopped earlier due to a NULL pointer,
  without having found the student. There will never be NULL spots
  between entries during program execution*/
  if (pos == database_ptr->size || database_ptr->entries[pos] == NULL) {
    return(1);
  }
  
  return(0);
}

/*Attempts to add student to database. 1 for failure, 0 for success*/
int add_student (database_student* database_ptr, unsigned long int aem, unsigned short int courses, char first_name[], char second_name[], int plus_minus) {
  int pos;
  int i;
  entry **entries;
  entry *new_entry;

  if (database_ptr->sorted) {
    pos = binary_basic_find (database_ptr, aem);
    if (pos == -1) {
      if (database_ptr->valid_entries < database_ptr->size) {
        pos = database_ptr->valid_entries;
      }
      else {
        pos = database_ptr->size;
      }
    }
  }
  else {
    pos = linear_basic_find (database_ptr, aem);
  }
  database_ptr->comparisons = 0;

  /*This means we found a student and stopped early. Reversing conditions
  in find function to avoid having to call it*/
  if (pos < database_ptr->size && database_ptr->entries[pos] != NULL) {
    return(1);
  }

  if (database_ptr->size == pos) {
    entries = (entry **) realloc(database_ptr->entries, (database_ptr->size + plus_minus)*sizeof(new_entry));
    /*Checking for memory allocation failure*/
    if (entries != NULL) {
      new_entry = (entry*) malloc(sizeof(*new_entry));
      /*Same as above*/
      if (new_entry == NULL) {
        entries = (entry **) realloc(database_ptr->entries, (database_ptr->size - plus_minus)*sizeof(new_entry));
        database_ptr->entries = entries;
        return(1);
      }
      database_ptr->entries = entries;
      database_ptr->entries[pos] = new_entry;
      database_ptr->entries[pos]->student_AEM = aem;
      database_ptr->entries[pos]->courses_due = courses;
      strcpy(database_ptr->entries[pos]->student_name.name1, first_name);
      strcpy(database_ptr->entries[pos]->student_name.name2, second_name);
      database_ptr->size += plus_minus;
      for (i = pos + 1; i < database_ptr->size; i++) {
        database_ptr->entries[i] = NULL;
      }
      database_ptr->valid_entries++;
      database_ptr->sorted = 0;
      return(0);
    }
    return(1);
  }

  new_entry = (entry*) malloc (sizeof(*new_entry));
  if (new_entry == NULL) {
    return(1);
  }
  database_ptr->entries[pos] = new_entry;
  database_ptr->entries[pos]->student_AEM = aem;
  database_ptr->entries[pos]->courses_due = courses;
  strcpy(database_ptr->entries[pos]->student_name.name1, first_name);
  strcpy(database_ptr->entries[pos]->student_name.name2, second_name);
  database_ptr->valid_entries++;
  database_ptr->sorted = 0;
  return(0);
}

/*Changes student info based on AEM. 1 for failure, 0 for success*/
int modify_student (database_student* database_ptr, unsigned long int aem, unsigned short int courses) {
  int pos;

  if (database_ptr->sorted) {
    pos = binary_basic_find (database_ptr, aem);
    if (pos == -1) {
      if (database_ptr->valid_entries < database_ptr->size) {
        pos = database_ptr->valid_entries;
      }
      else {
        pos = database_ptr->size;
      }
    }
  }
  else {
    pos = linear_basic_find (database_ptr, aem);
  }
  database_ptr->comparisons = 0;

  /*Same philosophy as before. Avoiding calling find function so we just copy
  its conditions this time, since now we want to see if we did not find the
  student*/
  if (pos == database_ptr->size || database_ptr->entries[pos] == NULL) {
    return(1);
  }
  database_ptr->entries[pos]->courses_due = courses;
  return(0);
}

/*Attempts to remove student from database. 1 for failure, 0 for success*/
int remove_student (database_student* database_ptr, unsigned long int aem, int plus_minus) {
  int pos;
  int i;
  int open_spaces = 0;
  entry** entries;

  if (database_ptr->sorted) {
    pos = binary_basic_find (database_ptr, aem);
    if (pos == -1) {
      if (database_ptr->valid_entries < database_ptr->size) {
        pos = database_ptr->valid_entries;
      }
      else {
        pos = database_ptr->size;
      }
    }
  }
  else {
    pos = linear_basic_find (database_ptr, aem);
  }
  database_ptr->comparisons = 0;

  if (pos == database_ptr->size || database_ptr->entries[pos] == NULL) {
    return(1);
  }

  free(database_ptr->entries[pos]);
  database_ptr->valid_entries--;
  database_ptr->sorted = 0;
  if (pos != database_ptr->size) {
    database_ptr->entries[pos] = database_ptr->entries[database_ptr->valid_entries];
    database_ptr->entries[database_ptr->valid_entries] = NULL;
  }

  for (i = database_ptr->valid_entries; i < database_ptr->size; i++) {
    if (database_ptr->entries[i] == NULL) {
      open_spaces++;
    }
  }

  if (open_spaces >= plus_minus) {
    database_ptr->entries = (entry**) realloc (database_ptr->entries, (database_ptr->size - plus_minus)*sizeof(*entries));
    database_ptr->size -= plus_minus;
  }

  return(0);
}

/*Sorts students based on ascending AEM value*/
void sort_database (database_student* database_ptr) {
  int i,j,key;
  entry* temp_ptr;

  for (i = 1; i < database_ptr->valid_entries; i++) {
    key = database_ptr->entries[i]->student_AEM;
    j = i - 1;
    database_ptr->comparisons++;
    while (j >= 0 && database_ptr->entries[j]->student_AEM > key) {
      /*We need an extra variable to move around our values. We need to
      swap them and remember one, otherwise it'll be overwritten and lost*/
      temp_ptr = database_ptr->entries[j + 1];
      database_ptr->entries[j + 1] = database_ptr->entries[j];
      database_ptr->entries[j] = temp_ptr;
      database_ptr->comparisons++;
      j--;
    }
    if (j < 0) {
      database_ptr->comparisons--;
    }
    database_ptr->entries[j + 1]->student_AEM = key;
  }
  /*Note for comparisons: If we enter the above "while" loop normally, all comparisons are counted
  without issue (since the logical condition has been checked) by adding inside this loop. There are
  2 ways to avoid continuing/entering the "while" loop: either the value on our "j" cell is no longer bigger than
  our key, in which case we have our sorted sub-array and a comparison has been made and needs to be counted,
  or we've run and sorted the entire array in backwards order until j is negative, in which case a comparison has not been
  made. To account for these scenarios, in which we avoid entering/continuing the "while" loop, we add prematurely before
  the loop starts, and later check "j" value to determine if we need to subtract from a potentially erroneous value*/

  database_ptr->sorted = 1;
}

/*Prints student info in database*/
void print_student_info (database_student* database_ptr) {
  int i;

  printf("\n##\n");
  for (i = 0; (i < database_ptr->size) && (database_ptr->entries[i] != NULL); i++) {
    printf("%lu %s %s %hu\n", database_ptr->entries[i]->student_AEM, database_ptr->entries[i]->student_name.name1, database_ptr->entries[i]->student_name.name2, database_ptr->entries[i]->courses_due);
  }
}

/*Frees student info allocated memory from heap*/
void clear_memory (database_student* database_ptr) {
  int i;

  for (i = 0; (i < database_ptr->size) && (database_ptr->entries[i] != NULL); i++) {
    free(database_ptr->entries[i]);
  }
}



