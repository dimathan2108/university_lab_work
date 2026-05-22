/* ONOMATEPWNYMO: DIMITRIS ATHANASIOU
   AEM: 03452
 */
/*Data base for university students' information using dynamically allocated memory to resize database
during addition or removal of students' data from it (exact size change decided by user-given arguments)
Uses hash table to quickly search student entries based on name key*/
#include"project2.h"
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<string.h>
#include<stdlib.h>

typedef struct {
  char name1[NAMESIZE];
  char name2[NAMESIZE];
} name;

struct list_course {
  unsigned short int code_course;
  struct list_course* nxt_course;
};

struct entry {
  unsigned long int student_AEM;
  name student_name;
  unsigned short int courses_due;
  struct list_course* list_head;
  struct list_course all_courses;
  struct entry* hash_nxt_entry;
  struct entry* hash_prv_entry;
};

typedef struct {
  struct entry** entries;
  int size;
  /*For tidier code since we use a pointer to this struct in every function, we can store
  various related values here for convenience*/
  int valid_entries;
  int sorted;
  unsigned long int comparisons;
  struct entry** hash_table;
  int curr_hash_size;
  int init_hash_size;
  double load_factor;
} database_student;

void init_database (database_student* database_ptr, int size_database);
void clear_input_stream (void);
unsigned short int name_trimming_and_capitals (char* name_string, char final_name[]);
int linear_basic_find (database_student* database_ptr, unsigned long int aem);
int binary_basic_find (database_student* database_ptr, unsigned long int aem); 
int find_student (database_student* database_ptr, unsigned long int aem);
void basic_add_entry (database_student* database_ptr, unsigned long int aem, unsigned short int courses, int* pos_database, char first_name[], char second_name[]);
int add_student (database_student* database_ptr, unsigned long int aem, unsigned short int courses, char first_name[], char second_name[], int plus_minus);
int modify_student (database_student* database_ptr, unsigned long int aem, unsigned short int courses);
int remove_student (database_student* database_ptr, unsigned long int aem, int plus_minus);
void sort_database (database_student* database_ptr);
void print_student_info (database_student* database_ptr);
void clear_memory (database_student* database_ptr);

int check_AEM_database (database_student* database_ptr, unsigned long int aem, int *pos_database);
void course_list_traverse (database_student* database_ptr, unsigned short int what_course, int pos_database, int *list_pos, struct list_course** curr, struct list_course** prv);
int register_course (database_student* database_ptr, unsigned long int aem, unsigned short int what_course);
int unregister_course (database_student* database_ptr, unsigned long int aem, unsigned short int what_course);
int is_registered_to_course (database_student* database_ptr, unsigned long int aem, unsigned short int what_course);
int print_listed_courses (database_student* database_ptr, unsigned long int aem);
void course_list_clear (struct list_course* curr);
unsigned long int hash_function (char* last_name);
void hash_bucket_add (database_student* database_ptr, int pos_database);
void in_add_rehashing_table (database_student* database_ptr);
void in_rmv_rehashing_table (database_student* database_ptr);
void find_by_name (database_student* database_ptr, char last_name[]);
void print_by_name (database_student* database_ptr);
void init_hash_table (database_student* database_ptr, int size_hash_table, int rehashed_check);
void init_hash_buckets (database_student* database_ptr, struct entry* bucket_pointer, int h_pos);
void hash_table_clear (database_student* database_ptr);

int main (int argc, char *argv[]) {
  char what_function;
  char *scan_name1; /*Pointers for %ms dynamic memory scanf usage*/
  char *scan_name2;
  char name1_student[NAMESIZE];
  char name2_student[NAMESIZE];
  int temp_function_value;
  unsigned short int trimming_check1 = 0,trimming_check2 = 0;
  unsigned long int AEM_entry;
  unsigned short int courses_entry;
  unsigned short int enter_course;
  database_student entries_database;
  int pos_binary;
  unsigned short int freed_memory_check = 0; /*Needed counter to remember if we freed memory before trying to quit program so we don't attempt a double - free on heap*/

  if (argc != 4) {
    return(42);
  }
  entries_database.entries = (struct entry**) malloc (atoi(argv[1])*sizeof(*(entries_database.entries)));
  if (entries_database.entries == NULL) {
    return(43);
  }
  entries_database.hash_table = (struct entry**) malloc(atoi(argv[3])*sizeof(*(entries_database.hash_table)));
  if (entries_database.hash_table == NULL) {
    return(43);
  }
  init_database (&entries_database, atoi(argv[1]));
  init_hash_table (&entries_database, atoi(argv[3]), 0);
  
  while (1) {
    scanf(" %c", &what_function);
    /*Wrong input*/
    if (what_function != 'a' && what_function != 'r' && what_function != 'f' && what_function != 'p' && what_function != 'c' && what_function != 'm' && what_function != 's' && what_function != 'n' && what_function != 't' && what_function != 'g' && what_function != 'u' && what_function != 'l' && what_function != 'i' && what_function != 'q') {
      printf("\nInvalid command.\n");
      clear_input_stream();
    }
    /*Add student option*/
    if (what_function == 'a') {
      scanf(" %lu %ms %ms %hu", &AEM_entry, &scan_name1, &scan_name2, &courses_entry);
      if (AEM_entry == 0 || courses_entry == 0) {
        free(scan_name1);
        free(scan_name2);
        printf("\nInvalid input.\n");
      }
      else {
        trimming_check1 = name_trimming_and_capitals(scan_name1, name1_student);
        trimming_check2 = name_trimming_and_capitals(scan_name2, name2_student);
        if (trimming_check1 || trimming_check2) {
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
    /*Register a student to a course option*/
    else if (what_function == 'g') {
      scanf(" %lu %hu", &AEM_entry, &enter_course);
      if (AEM_entry == 0 || enter_course == 0) {
        printf("\nInvalid input.\n");
        clear_input_stream();
      }
      else {
        temp_function_value = register_course (&entries_database, AEM_entry, enter_course);
        if(!temp_function_value) {
          printf("\nG-OK %lu %hu\n", AEM_entry, enter_course);
        }
        else if (temp_function_value == 1) {
          printf("\nG-NOK %lu\n", AEM_entry);
        }
        else if (temp_function_value == 2) {
          printf("\nG-NOK %hu\n", enter_course);
        }
        else if (temp_function_value == 3) {
          printf("\nG-NOK MEM\n");
        }
      }
    }
    /*Unregister student from a course option*/
    else if (what_function == 'u') {
      scanf(" %lu %hu", &AEM_entry, &enter_course);
      if (AEM_entry == 0 || enter_course == 0) {
        printf("\nInvalid input.\n");
        clear_input_stream();
      }
      else {
        temp_function_value = unregister_course (&entries_database, AEM_entry, enter_course);
        if (!temp_function_value) {
          printf("\nU-OK %lu %hu\n", AEM_entry, enter_course);
        }
        else if (temp_function_value == 1) {
          printf("\nU-NOK %lu\n", AEM_entry);
        }
        else if (temp_function_value == 2) {
          printf("\nU-NOK %hu\n", enter_course);
        }
      }
    }
    /*Remove student option*/
    else if (what_function == 'r') {
      scanf(" %lu", &AEM_entry);
      if (!AEM_entry) {
        printf("\nInvalid input.\n");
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
        printf("\nInvalid input.\n");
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
        printf("\nInvalid input.\n");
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
    /*Find student by last name option*/
    else if (what_function == 'n') {
      scanf(" %ms", &scan_name2);
      if (name_trimming_and_capitals(scan_name2, name2_student)) {
        printf("\nTrimmed name(s).\n");
      }
      find_by_name (&entries_database, name2_student);
      fprintf(stderr, "\n@%lu\n", entries_database.comparisons);
      entries_database.comparisons = 0;
    }
    /*Find course in student's registered courses list option*/
    else if (what_function == 'i') {
      scanf(" %lu %hu", &AEM_entry, &enter_course);
      if (AEM_entry == 0 || enter_course == 0) {
        printf("\nInvalid input.\n");
        clear_input_stream();
      }
      else {
        temp_function_value = is_registered_to_course (&entries_database, AEM_entry, enter_course);
        if (!temp_function_value) {
          printf("\nYES\n");
        }
        else if (temp_function_value == 2) {
          printf("\nNO\n");
        }
        else if (temp_function_value == 1) {
          printf("\nI-NOK %lu\n", AEM_entry);
        }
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
    else if (what_function == 't') {
      print_by_name(&entries_database);
    }
    /*Print all registered courses of a student option*/
    else if (what_function == 'l') {
      scanf(" %lu", &AEM_entry);
      if (!AEM_entry) {
        printf("\nInvalid input.\n");
        clear_input_stream();
      }
      else {
        if (print_listed_courses(&entries_database, AEM_entry)) {
          printf("\nL-NOK %lu\n", AEM_entry);
        }
      }
    }
    /*Free memory allocated to students option*/
    else if (what_function == 'c') {
      clear_memory (&entries_database);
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
      hash_table_clear(&entries_database);
      free(entries_database.hash_table);
      free(entries_database.entries);
      return(0);
    }
  }
	
	return 0;
}

/*Initializes the appropriate values in database(except hash table)*/
void init_database (database_student* database_ptr, int size_database) {
  int i;

  for (i = 0; i < size_database; i++) {
    database_ptr->entries[i] = NULL;
  }
  database_ptr->size = size_database;
  database_ptr->valid_entries = 0;
  database_ptr->sorted = 0;
  database_ptr->comparisons = 0;
  return;
}

/*Initializes appropriate values in hash table inside database*/
void init_hash_table (database_student* database_ptr, int size_hash_table, int rehashed_check) {
  int i;

  /*If we want to expand and rehash the table, we need to initialize
  half the table starting from the middle*/
  if (rehashed_check) {
    i = size_hash_table / 2;
  }
  /*This case triggers only during program start, only scenario where
  we need to initialize and allocate memory beginning from start of
  table*/
  else {
    database_ptr->init_hash_size = size_hash_table;
    i = 0;
  }
  for (i = i; i < size_hash_table; i++) {
    database_ptr->hash_table[i] = (struct entry*) malloc(sizeof(struct entry));
    database_ptr->hash_table[i]->student_AEM = 0;
    database_ptr->hash_table[i]->courses_due = 0;
    database_ptr->hash_table[i]->list_head = NULL;
    database_ptr->hash_table[i]->student_name.name2[0] = '\0';
    database_ptr->hash_table[i]->hash_nxt_entry = database_ptr->hash_table[i];
    database_ptr->hash_table[i]->hash_prv_entry = database_ptr->hash_table[i];
  }
  database_ptr->curr_hash_size = size_hash_table;
}

/*For invalid inputs, clears buffer and prints message*/
void clear_input_stream (void) {
  char clear_buffer;

  while ((clear_buffer = getchar()) != '\n') {
  }
}

/*Manipulates name if needed (capitalization, trimming too long names). Returns 1 if trimming was done, 0 otherwise*/
unsigned short int name_trimming_and_capitals (char* name_string, char final_name[]) {
  int i;
  int return_value = 0;

  strncpy(final_name, name_string, NAMESIZE);
  /*If given string is a smaller name than NAMESIZE characters, strncpy function
  will place null character(s). If given string is equal/bigger, then a null character
  won't be placed and we know we have to trim the name based on below "if" condition*/
  if (final_name[NAMESIZE - 1] != '\0') {
    return_value = 1;
  }
  final_name[NAMESIZE - 1] = '\0';
  free(name_string);


  for (i = 0; i < NAMESIZE; i++) {
    if (islower(final_name[i])) {
      final_name[i] = toupper(final_name[i]);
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

/*Attempts to find a student based on their last name. Returns position of student in database if succesful, NULL if not*/
void find_by_name (database_student* database_ptr, char last_name[]) {
  struct entry* curr;
  unsigned short int hash_pos;
  int name_comparison;

  hash_pos = hash_function (last_name) % database_ptr->curr_hash_size;
  /*Name isn't found, hash function pointing us to empty list*/
  if (database_ptr->hash_table[hash_pos]->hash_nxt_entry == database_ptr->hash_table[hash_pos]) {
    database_ptr->comparisons = 0;
    printf("\nN-NOK %s\n", last_name);
    return;
  }

  for (curr = database_ptr->hash_table[hash_pos]->hash_nxt_entry; ((name_comparison = strcmp(last_name, curr->student_name.name2)) != 0) && (curr->student_AEM != 0); curr = curr->hash_nxt_entry) {
    database_ptr->comparisons++;
  }
  /*In case loop ended early comparison was made but not counted*/
  database_ptr->comparisons++;
  /*Name is found*/
  if (name_comparison == 0) {
    printf("\nN-OK %s\n", last_name);
    while (!strcmp(last_name, curr->student_name.name2)) {
      printf("%s %lu %hu\n", curr->student_name.name1, curr->student_AEM, curr->courses_due);
      database_ptr->comparisons++;
      curr = curr->hash_nxt_entry;
    }
  }
  /*Name isn't found*/
  if (name_comparison != 0) {
    printf("\nN-NOK %s\n", last_name);
    return;
  }

  return;
}

/*Attempts to add student to database. 1 for failure, 0 for success*/
int add_student (database_student* database_ptr, unsigned long int aem, unsigned short int courses, char first_name[], char second_name[], int plus_minus) {
  int pos;
  int i;
  struct entry **entries;
  struct entry *new_entry;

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
    entries = (struct entry **) realloc(database_ptr->entries, (database_ptr->size + plus_minus)*sizeof(new_entry));
    /*Checking for memory allocation failure*/
    if (entries != NULL) {
      new_entry = (struct entry*) malloc(sizeof(*new_entry));
      /*Same as above*/
      if (new_entry == NULL) {
        entries = (struct entry **) realloc(database_ptr->entries, (database_ptr->size - plus_minus)*sizeof(new_entry));
        database_ptr->entries = entries;
        return(1);
      }
      database_ptr->entries = entries;
      database_ptr->entries[pos] = new_entry;
      basic_add_entry (database_ptr, aem, courses, &pos, first_name, second_name);
      database_ptr->size += plus_minus;
      for (i = pos + 1; i < database_ptr->size; i++) {
        database_ptr->entries[i] = NULL;
      }
      /*Rehashing table if needed*/
      if (database_ptr->load_factor >= HIGH_LOAD) {
        in_add_rehashing_table (database_ptr);
      }
      /*Adding new entry in hash table buckets*/
      hash_bucket_add (database_ptr, pos);
      /*Recalculate load factor since new entry was added*/
      database_ptr->load_factor = (double) database_ptr->valid_entries / database_ptr->curr_hash_size;
      return(0);
    }
    return(1);
  }

  new_entry = (struct entry*) malloc (sizeof(*new_entry));
  if (new_entry == NULL) {
    return(1);
  }
  database_ptr->entries[pos] = new_entry;
  basic_add_entry (database_ptr, aem, courses, &pos, first_name, second_name);
  /*Rehashing if needed*/
  if (database_ptr->load_factor >= HIGH_LOAD) {
    in_add_rehashing_table (database_ptr);
  }
  /*Adding new entry in hash table buckets*/
  hash_bucket_add (database_ptr, pos);
  /*Recalculate load factor since new entry was added*/
  database_ptr->load_factor = (double) database_ptr->valid_entries / database_ptr->curr_hash_size;
  return(0);
}

/*Basic data copying function to avoid repeating code while adding new student to database*/
void basic_add_entry (database_student* database_ptr, unsigned long int aem, unsigned short int courses, int* pos_database, char first_name[], char second_name[]) {
  int pos = *pos_database;

  database_ptr->entries[pos]->student_AEM = aem;
  database_ptr->entries[pos]->courses_due = courses;
  strcpy(database_ptr->entries[pos]->student_name.name1, first_name);
  strcpy(database_ptr->entries[pos]->student_name.name2, second_name);
  database_ptr->entries[pos]->list_head = NULL;
  database_ptr->sorted = 0;
  database_ptr->valid_entries++;
  database_ptr->load_factor = (double) database_ptr->valid_entries / database_ptr->curr_hash_size;
  return;
}

/*Hash function for hash table*/
unsigned long int hash_function (char* last_name) {
  unsigned long int hash = 5381;
  int c;

  while ((c = *last_name++)) {
    hash = ((hash << 5) + hash) + c;
  }

  return (hash);
}

/*Function that manages addition to hash table buckets using doubly-linked lists*/
void hash_bucket_add (database_student* database_ptr, int pos_database) {
  unsigned short int hash_pos;
  struct entry* curr;
  int name_comparison;

  hash_pos = hash_function (database_ptr->entries[pos_database]->student_name.name2) % database_ptr->curr_hash_size;
  /*Case where list is empty (contains only sentinel node)*/
  if (database_ptr->hash_table[hash_pos]->hash_nxt_entry == database_ptr->hash_table[hash_pos]) {
    database_ptr->hash_table[hash_pos]->hash_nxt_entry = database_ptr->entries[pos_database];
    database_ptr->hash_table[hash_pos]->hash_prv_entry = database_ptr->entries[pos_database];
    database_ptr->entries[pos_database]->hash_nxt_entry = database_ptr->hash_table[hash_pos];
    database_ptr->entries[pos_database]->hash_prv_entry = database_ptr->hash_table[hash_pos];
    return;
  }

  for (curr = database_ptr->hash_table[hash_pos]->hash_nxt_entry; ((name_comparison = strcmp(database_ptr->entries[pos_database]->student_name.name2, curr->student_name.name2)) > 0); curr = curr->hash_nxt_entry) {
    if (curr->hash_nxt_entry->student_AEM == 0) {
      break;
    }
  }

  /*If two names are the same, there may be multiple entries already with that same name in the list. If
  the AEM value of the new entry is larger, we need to traverse this sub-list until we find a bigger
  value to keep the list sorted. After this we can do the assignments to the actual list itself*/
  if (name_comparison == 0) {
    while (!(name_comparison = strcmp(database_ptr->entries[pos_database]->student_name.name2, curr->student_name.name2)) && (curr->student_AEM < database_ptr->entries[pos_database]->student_AEM)) {
      /*If we're at the end of the actual list, we don't need to do anything*/
      if (curr->hash_nxt_entry == database_ptr->hash_table[hash_pos]) {
        break;
      }
      curr = curr->hash_nxt_entry;
    }
  }

  /*Case where new element is added before another, either due to alphabetical order or because we found
  same name and AEM of new entry is smaller*/
  if (name_comparison < 0 || ((name_comparison == 0) && (curr->student_AEM > database_ptr->entries[pos_database]->student_AEM))) {
    curr->hash_prv_entry->hash_nxt_entry = database_ptr->entries[pos_database];
    database_ptr->entries[pos_database]->hash_prv_entry = curr->hash_prv_entry;
    database_ptr->entries[pos_database]->hash_nxt_entry = curr;
    curr->hash_prv_entry = database_ptr->entries[pos_database];
  }
  /*Case where new element is added after another, either because we've traversed the entire list or because we found
  same name and AEM value of new entry is bigger*/
  else if (name_comparison > 0 || ((name_comparison == 0) && (curr->student_AEM < database_ptr->entries[pos_database]->student_AEM))) {
    database_ptr->entries[pos_database]->hash_nxt_entry = curr->hash_nxt_entry;
    database_ptr->entries[pos_database]->hash_prv_entry = curr;
    curr->hash_nxt_entry->hash_prv_entry = database_ptr->entries[pos_database];
    curr->hash_nxt_entry = database_ptr->entries[pos_database];
  }
  return;
}

/*Function to rehash table if load factor exceeds a certain value during
the addition of new entry to database*/
void in_add_rehashing_table (database_student* database_ptr) {
  int i;
  struct entry** hash_table;

  hash_table = (struct entry**) realloc (database_ptr->hash_table, (database_ptr->curr_hash_size*2)*sizeof(struct entry*));
  if (hash_table != NULL) {
    database_ptr->hash_table = hash_table;
    /*Clear the doubly-linked list pointers and set them to NULL*/
    for (i = 0; i < database_ptr->curr_hash_size; i++) {
      init_hash_buckets(database_ptr, database_ptr->hash_table[i]->hash_nxt_entry, i);
      database_ptr->hash_table[i]->hash_nxt_entry = database_ptr->hash_table[i];
      database_ptr->hash_table[i]->hash_prv_entry = database_ptr->hash_table[i];
    }
    /*Initialize the new spots*/
    database_ptr->curr_hash_size = database_ptr->curr_hash_size*2;
    init_hash_table (database_ptr, database_ptr->curr_hash_size, 1);
    /*The actual rehashing of every existing entry in database*/
    for (i = 0; i < database_ptr->valid_entries - 1; i++) {
      hash_bucket_add(database_ptr, i);
    }
  }
  
  return;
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
  struct entry** entries;
  struct entry* find_pointer;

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

  course_list_clear(database_ptr->entries[pos]->list_head);
  /*Hash table bucket management during removal*/
  i = hash_function(database_ptr->entries[pos]->student_name.name2) % database_ptr->curr_hash_size;
  for (find_pointer = database_ptr->hash_table[i]->hash_nxt_entry; find_pointer->student_AEM != database_ptr->entries[pos]->student_AEM; find_pointer = find_pointer->hash_nxt_entry);
  find_pointer->hash_prv_entry->hash_nxt_entry = find_pointer->hash_nxt_entry;
  find_pointer->hash_nxt_entry->hash_prv_entry = find_pointer->hash_prv_entry;
  find_pointer->hash_nxt_entry = NULL;
  find_pointer->hash_prv_entry = NULL;
  free(database_ptr->entries[pos]);
  database_ptr->valid_entries--;
  database_ptr->load_factor = (double) database_ptr->valid_entries / database_ptr->curr_hash_size;
  database_ptr->sorted = 0;
  if (pos != database_ptr->size) {
    database_ptr->entries[pos] = database_ptr->entries[database_ptr->valid_entries];
    database_ptr->entries[database_ptr->valid_entries] = NULL;
  }
  /*Rehash table if needed*/
  if (database_ptr->load_factor <= LOW_LOAD && ((database_ptr->curr_hash_size / 2) >= database_ptr->init_hash_size)) {
    in_rmv_rehashing_table (database_ptr);
  }
  database_ptr->load_factor = (double) database_ptr->valid_entries / database_ptr->curr_hash_size;

  for (i = database_ptr->valid_entries; i < database_ptr->size; i++) {
    if (database_ptr->entries[i] == NULL) {
      open_spaces++;
    }
  }

  if (open_spaces >= plus_minus) {
    database_ptr->entries = (struct entry**) realloc (database_ptr->entries, (database_ptr->size - plus_minus)*sizeof(*entries));
    database_ptr->size -= plus_minus;
  }

  return(0);
}

/*Function to rehash table if load factor goes under a certain value,
during removal of entry from database*/
void in_rmv_rehashing_table (database_student* database_ptr) {
  int i;

  for (i = 0; i < database_ptr->curr_hash_size; i++) {
    init_hash_buckets (database_ptr, database_ptr->hash_table[i]->hash_nxt_entry, i);
    database_ptr->hash_table[i]->hash_nxt_entry = database_ptr->hash_table[i];
    database_ptr->hash_table[i]->hash_prv_entry = database_ptr->hash_table[i];
  }
  for (i = database_ptr->curr_hash_size / 2; i < database_ptr->curr_hash_size; i++) {
    free(database_ptr->hash_table[i]);
    database_ptr->hash_table[i] = NULL;
  }
  database_ptr->curr_hash_size = database_ptr->curr_hash_size / 2;
  database_ptr->hash_table = (struct entry**) realloc(database_ptr->hash_table, database_ptr->curr_hash_size*sizeof(struct entry*));
  for (i = 0; i < database_ptr->valid_entries; i++) {
    hash_bucket_add (database_ptr, i);
  } 

  return;
}

/*Sorts students based on ascending AEM value*/
void sort_database (database_student* database_ptr) {
  int i,j,key;
  struct entry* temp_ptr;

  for (i = 1; i < database_ptr->valid_entries; i++) {
    key = database_ptr->entries[i]->student_AEM;
    temp_ptr = database_ptr->entries[i];
    j = i - 1;
    database_ptr->comparisons++;
    while (j >= 0 && database_ptr->entries[j]->student_AEM > key) {
      database_ptr->entries[j + 1] = database_ptr->entries[j];
      database_ptr->comparisons++;
      j--;
    }
    if (j < 0) {
      database_ptr->comparisons--;
    }
    database_ptr->entries[j + 1] = temp_ptr;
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

/*Prints student information using hash table and the doubly linked list*/
void print_by_name (database_student* database_ptr) {
  int *bucket_size;
  int largest_bucket = 0;
  int i;
  struct entry* curr;

  bucket_size = (int*) malloc (database_ptr->curr_hash_size*sizeof(int));
  for (i = 0; i < database_ptr->curr_hash_size; i++) {
    bucket_size[i] = 0;
    for (curr = database_ptr->hash_table[i]->hash_nxt_entry; curr->student_AEM != 0; curr = curr->hash_nxt_entry) {
      bucket_size[i]++;
    }
    if (bucket_size[i] > largest_bucket) {
      largest_bucket = bucket_size[i];
    }
  }

  printf("\n##\n%d %d %.2lf %d\n", database_ptr->curr_hash_size, database_ptr->valid_entries, database_ptr->load_factor, largest_bucket);
  for (i = 0; i < database_ptr->curr_hash_size; i++) {
    printf("%d %d", i, bucket_size[i]);
    for (curr = database_ptr->hash_table[i]->hash_nxt_entry; curr->student_AEM != 0; curr = curr->hash_nxt_entry) {
      printf(" [ %lu %s %s %hu ]", curr->student_AEM, curr->student_name.name1, curr->student_name.name2, curr->courses_due);
    }
    printf("\n\n");
  }
  free(bucket_size);
  return;
}

/*Checks database for student entry. Returns 0 for success, 1 for failure*/
int check_AEM_database (database_student* database_ptr, unsigned long int aem, int *pos_database) {
  int temp;

  if (database_ptr->sorted) {
    *pos_database = binary_basic_find (database_ptr, aem);
    if (*pos_database == -1) {
      return(1);
    }
  }
  else {
    *pos_database = linear_basic_find (database_ptr, aem);
    temp = *pos_database;
    if (*pos_database == database_ptr->size || database_ptr->entries[temp] == NULL) {
      return(1);
    }
  }
  database_ptr->comparisons = 0;
  return(0);
}

/*Basic traversal of list to use during adding/removal of entry. To keep the simply-linked list
sorted, need to remember previous list node*/
void course_list_traverse (database_student* database_ptr, unsigned short int what_course, int pos_database, int *list_pos, struct list_course** curr, struct list_course** prv) {
    
  for (*curr = database_ptr->entries[pos_database]->list_head; (what_course > (*curr)->code_course && ((*curr)->nxt_course != NULL)); *prv = *curr, *curr = (*curr)->nxt_course) {
    (*list_pos)++;
  }
  return;
}

/*Attempts to register student to a course. 0 for success, 1 for failure to find student in database,
2 for finding the same course ID registered to a student, 3 for memory allocation failure*/
int register_course (database_student* database_ptr, unsigned long int aem, unsigned short int what_course) {
  int pos, where_in_list = 0;
  struct list_course* curr;
  struct list_course* prv;
  struct list_course* new_course;

  if (check_AEM_database (database_ptr, aem, &pos)) {
    return(1);
  }

  /*Empty list case. Different code because in simply-linked list we can't keep track
  of previous list node*/
  if (database_ptr->entries[pos]->list_head == NULL) {
    new_course = (struct list_course*)malloc(sizeof(struct list_course));
    if (new_course == NULL) {
      return(3);
    }
    database_ptr->entries[pos]->list_head = new_course;
    database_ptr->entries[pos]->list_head->code_course = what_course;
    database_ptr->entries[pos]->list_head->nxt_course = NULL;
  }
  else {
    course_list_traverse (database_ptr, what_course, pos, &where_in_list, &curr, &prv);
    if (what_course == curr->code_course) {
      return(2);
    }
    new_course = (struct list_course*)malloc(sizeof(struct list_course));
    if (new_course == NULL) {
      return(3);
    }
    /*Simply-linked list doesn't track previous node so different code is required
    to keep the list sorted*/
    if (what_course < curr->code_course) {
      /*Start of list*/
      if (!where_in_list) {
        database_ptr->entries[pos]->list_head = new_course;
        database_ptr->entries[pos]->list_head->code_course = what_course;
        database_ptr->entries[pos]->list_head->nxt_course = curr;
      }
      /*In between*/
      else {
      prv->nxt_course = new_course;
      prv->nxt_course->code_course = what_course;
      prv->nxt_course->nxt_course = curr;
      }
    }
    /*End of list*/
    else {
      curr->nxt_course = new_course;
      curr->nxt_course->code_course = what_course;
      curr->nxt_course->nxt_course = NULL;
    }
  }

  return(0);
}

/*Attempts to unregister student from a course. 0 for success, 1 if student wasn't found in database,
2 if student isn't registered in the course we tried to remove them from*/
int unregister_course (database_student* database_ptr, unsigned long int aem, unsigned short int what_course) {
  int pos, where_in_list = 0;
  struct list_course* curr;
  struct list_course* prv;

  if (check_AEM_database (database_ptr, aem, &pos)) {
    return(1);
  }

  if (database_ptr->entries[pos]->list_head == NULL) {
    return(2);
  }

  course_list_traverse (database_ptr, what_course, pos, &where_in_list, &curr, &prv);
  if (what_course == curr->code_course) {
    if (!where_in_list) {
      database_ptr->entries[pos]->list_head = curr->nxt_course;
      free(curr);
    }
    else {
      prv->nxt_course = curr->nxt_course;
      free(curr);
    }
    return(0);
  }
  return(2);
}

/*Searches for course ID in a student's registered courses list. 0 for success, 1 if student wasn't found in
database, 2 if student isn't registered in the course*/
int is_registered_to_course (database_student* database_ptr, unsigned long int aem, unsigned short int what_course) {
  int pos;
  struct list_course* curr;

  if (check_AEM_database (database_ptr, aem, &pos)) {
    return(1);
  }

  if (database_ptr->entries[pos]->list_head == NULL) {
    return(2);
  }

  /*List is sorted so if we find element that is greater than the key there's no point continuing search*/
  for (curr = database_ptr->entries[pos]->list_head; (what_course > curr->code_course) && (curr->nxt_course != NULL); curr = curr->nxt_course);

  /*Check to see if, when loop stopped, the two elements match*/
  if (what_course == curr->code_course) {
    return(0);
  }

  return(2);
}

/*Prints listed courses registered to a student. 0 for success, 1 if student wasn't found
in database*/
int print_listed_courses (database_student* database_ptr, unsigned long int aem) {
  int pos;
  struct list_course* curr;

  if (check_AEM_database (database_ptr, aem, &pos)) {
    return(1);
  }

  printf("\nL-OK %s %lu\n", database_ptr->entries[pos]->student_name.name2, aem);
  for (curr = database_ptr->entries[pos]->list_head; curr != NULL; curr = curr->nxt_course) {
    printf("%hu\n", curr->code_course);
  }
  return(0);
}

/*Frees student info allocated memory from heap*/
void clear_memory (database_student* database_ptr) {
  int i;

  /*Clear doubly-linked list pointers in buckets*/
  for (i = 0; i < database_ptr->curr_hash_size; i++) {
    init_hash_buckets (database_ptr, database_ptr->hash_table[i]->hash_nxt_entry, i);
    database_ptr->hash_table[i]->hash_nxt_entry = database_ptr->hash_table[i];
    database_ptr->hash_table[i]->hash_prv_entry = database_ptr->hash_table[i];
  }
  /*Clear simply-linked list with course IDs, free memory allocated to student entries
  and set relevant pointers to NULL*/
  for (i = 0; (i < database_ptr->size) && (database_ptr->entries[i] != NULL); i++) {
    course_list_clear (database_ptr->entries[i]->list_head);
    free(database_ptr->entries[i]);
    database_ptr->entries[i] = NULL;
  }
  /*Clear memory allocated to sentinel nodes before bringing hash table back
  to its original size*/
  for (i = database_ptr->init_hash_size; i < database_ptr->curr_hash_size; i++) {
    free(database_ptr->hash_table[i]);
  }
  database_ptr->curr_hash_size = database_ptr->init_hash_size;
  database_ptr->hash_table = realloc (database_ptr->hash_table, database_ptr->init_hash_size * sizeof(struct entry*));
  database_ptr->load_factor = 0;
  database_ptr->valid_entries = 0;
  database_ptr->size = 0;
}

/*Recursive function to clear allocated memory for list, starting from end of list*/
void course_list_clear (struct list_course* curr) {

  if (curr != NULL) {
    course_list_clear (curr->nxt_course);
    free(curr);
  }
}

/*Initialize doubly linked list pointers to NULL before rehashing table*/
void init_hash_buckets (database_student* database_ptr, struct entry* bucket_pointer, int hash_pos) {

  if (bucket_pointer != database_ptr->hash_table[hash_pos]) {
    init_hash_buckets (database_ptr, bucket_pointer->hash_nxt_entry, hash_pos);
    bucket_pointer->hash_nxt_entry = NULL;
    bucket_pointer->hash_prv_entry = NULL;
  }
}

/*Clear allocated memory for hash table sentinels*/
void hash_table_clear (database_student* database_ptr) {
  int i;

  for (i = 0; i < database_ptr->curr_hash_size; i++) {
    free(database_ptr->hash_table[i]);
  }
}