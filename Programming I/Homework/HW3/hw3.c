/* Program that creates weekly lecture schedule for a university year.
   Has a function menu through which user can add or delete courses,
   assign lectures, print the weekly schedule and listed courses.
 * ONOMATEPWNYMO : DIMITRIS ATHANASIOU
 * AEM : 03452
 */

#include"hw3.h"
#include<stdio.h>
#include<string.h>
#include<stdlib.h>

struct course {
	int subject;
	char professor[MAX_NAME_LEN];
	int student_num;
};
typedef struct course courseT;

struct classroom {
	int capacity;
	courseT *course_ptr[WORKING_HOURS][WORKING_DAYS];
};
typedef struct classroom classroomT;

courseT *find_course (courseT courses[], int subject_code);
int add_course (courseT courses[], int subject_code, int student_amount, char professor_name[]);
void print_courses (courseT courses[]);
int classroom_assignment (classroomT classroom_info[], courseT *subject_ptr, int class_duration);
void print_classroom_schedule (classroomT *classroom_ptr);
void print_weekly_schedule (classroomT classroom_info[]);
int delete_lecture (courseT courses[], int subject_code, classroomT classroom_info[]);

int main (int argc, char *argv[]) {
	courseT all_courses[MAX_COURSES] = { {0, {'\0'}, 0} };
	classroomT all_classrooms[MAX_ROOMS] = { {0, {{'\0'},{'\0'}}} };
	int i,j;
	char menu_choice, clear_buffer;
	char prof_name[MAX_NAME_LEN] = {'\0'};
	char format_string[20];
	int course_code, enlisted_students, temp_function_value;
	int lecture_length, s_option_validity = 0;
	courseT *lecture_ptr = NULL;

	sprintf(format_string, "%%%ds %%d %%d", MAX_NAME_LEN - 1);

	/*Arguments passed validity check*/
	if (argc == 1) {
		printf("Incorrect command-line arguments!\n");
		return(0);
	}
	i = 1;
	while (argv[i] != NULL) {
		if ((atoi(argv[i]) <= 0) || (atoi(argv[i]) < atoi(argv[i - 1])) || (argc > MAX_ROOMS + 1)) {
			printf("Incorrect command-line arguments!\n");
			return(0);
		}
		i++;
	}

	i = 1;
	for (j = 0; argv[i] != NULL; j++,i++) {
		all_classrooms[j].capacity = atoi(argv[i]);
	}

	/*Menu functions*/
	while (1) {
		print_menu();
		scanf(" %c", &menu_choice);
		if (menu_choice != 'q' && menu_choice != 'p' && menu_choice != 'a' && menu_choice != 'r' && menu_choice != 's' && menu_choice != 'c') {
			while ((clear_buffer = getchar()) != '\n') {
			}
			printf("Invalid choice.\n");
		}
		/*Quits program*/
		else if (menu_choice == 'q') {
			return(0);
		}
		/*Adds(or attempts to) a new course*/
		else if (menu_choice == 'a') {
			printf("Professor course students:\n");
			scanf(format_string, prof_name, &course_code, &enlisted_students);
			temp_function_value = add_course(all_courses, course_code, enlisted_students, prof_name);
			if (temp_function_value == 0) {
				printf("%d exists.\n", course_code);
			}
			else if (temp_function_value == 1) {
				printf("%d added.\n", course_code);
			}
			else if (temp_function_value == -1) {
				printf("No space.\n");
			}
		}
		/*Prints all listed courses*/
		else if (menu_choice == 'c') {
			print_courses(all_courses);
		}
		/*Assigns a classroom to a course for a lecture*/
		else if (menu_choice == 's') {
			printf("Course duration:\n");
			scanf("%d %d", &course_code, &lecture_length);
			if (lecture_length < 1) {
				printf("Invalid duration.\n");
				continue;
			}
			for (i = 0; i < MAX_COURSES; i++) {
				if (all_courses[i].subject != course_code && (i == MAX_COURSES - 1)) {
					printf("%d not found.\n", course_code);
				}
				else if (all_courses[i].subject == course_code) {
					s_option_validity = 1;
					break;
				}
			}
			/*This means we found the course for which we want to schedule
            a lecture. Now we can call the respective function*/
			if (s_option_validity == 1) {
				s_option_validity--;
				lecture_ptr = &all_courses[i];
				temp_function_value = classroom_assignment(all_classrooms, lecture_ptr, lecture_length);
				if (temp_function_value == -1) {
					printf("%d not scheduled.\n", course_code);
				}
				else {
					printf("%d scheduled in %d.\n", course_code, temp_function_value);
				}
			}
		}
		/*Prints weekly schedule for classrooms*/
		else if (menu_choice == 'p') {
			print_weekly_schedule(all_classrooms);
		}
		/*Deletes a course as well as all scheduled lectures(if they exist)*/
		else if (menu_choice == 'r') {
			printf("Course:\n");
			scanf("%d", &course_code);
			if (delete_lecture(all_courses, course_code, all_classrooms)) {
				printf("%d deleted.\n", course_code);
			}
			else {
				printf("%d not deleted.\n", course_code);
			}
		}
	}

	return (0);
}

/*Looks for the course code in courses array.Three scenarios: there's a match,
there isn't and there's an open slot, there isn't and there isn't an open slot.
Returns appropriate address in each case for later use*/
courseT *find_course (courseT courses[], int subject_code) {
	int i;

	for (i = 0; i < MAX_COURSES && courses[i].professor != NULL; i++) {
		if (courses[i].subject == subject_code) {
			return(&courses[i]);
		}
	}

	for (i = 0; i < MAX_COURSES; i++) {
		if (courses[i].subject == 0) {
			return(&courses[i]);
		}
	}

	return(NULL);
}

/*Tries to add the details of a new course to the courses array.Based on
different scenarios (see find_course function) and the address value
at hand, decides what to do*/
int add_course (courseT courses[], int subject_code, int student_amount, char professor_name[]) {
	int i;
	courseT *courses_ptr = find_course(courses, subject_code);

	
	if (courses_ptr != NULL && (courses_ptr->subject != 0)) {
		return(0);
	}
	else if (courses_ptr != NULL && (courses_ptr->subject == 0)) {
		courses_ptr->subject = subject_code;
		for (i = 0; i < MAX_NAME_LEN; i++) {
			courses_ptr->professor[i] = professor_name[i];
		}
		courses_ptr->student_num = student_amount;
		return(1);
	}

	return(-1);
}

/*Prints all courses' information*/
void print_courses (courseT courses[]) {
	int i;
	int any_courses = 0;

	for (i = 0; i < MAX_COURSES; i++) {
		if (courses[i].subject == 0) {
			continue;
		}
		printf("[%d] %s %d\n", courses[i].subject, courses[i].professor, courses[i].student_num);
		any_courses = 1;
	}

	if (any_courses == 0) {
		printf("No courses.\n");
	}
}

/*Assigns a lecture to a classroom. Checks to see if there's an available
timeslot. Morning hours are preferred. Checks if lecturer is lecturing on
a different classroom during that timeslot*/
int classroom_assignment (classroomT classroom_info[], courseT *subject_ptr, int class_duration) {
	int i,days,hours;
	int prof_search1, prof_search2, prof_search3;
	int not_found_hours = 0;
	int duration_counter = 0;
	int stopped_halfway = 0;

	for (i = 0; i < MAX_ROOMS; i++) {
		if (classroom_info[i].capacity == 0) {
			continue;
		}
		else if (subject_ptr->student_num <= classroom_info[i].capacity) {
			/*Enters (pointer to a course) array*/
            /*Condition for loop is enough hours left in the day*/
			for (hours = 0; (hours + class_duration) < WORKING_HOURS + 1; hours++) {
				for (days = 0; days < WORKING_DAYS; days++) {
					/*We always want the morning hours. Checking every working
					day to see if there's a lecture before moving on to next
					timeslot*/
					if (classroom_info[i].course_ptr[hours][days] != NULL) {
					}
					else {
						/*We loop through classrooms array to check if
						lecturer is busy during those hours on a different
						classroom*/
						for (prof_search1 = 0; prof_search1 < MAX_ROOMS && (classroom_info[prof_search1].capacity != 0); prof_search1++) {
							if (prof_search1 == i) {
								continue;
							}
							prof_search3 = days;
							/*If the lecturer is busy in a different classroom,
                            we use an exit variable to leave the search loop*/
							for (prof_search2 = hours; duration_counter < class_duration; prof_search2++, duration_counter++) {
								if (classroom_info[prof_search1].course_ptr[prof_search2][prof_search3] != NULL && strcmp(classroom_info[prof_search1].course_ptr[prof_search2][prof_search3]->professor,subject_ptr->professor) == 0) {
									not_found_hours = 1;
									break;
								}
							}
							duration_counter = 0;
							/*Exits professor search loop*/
							if (not_found_hours == 1) {
								break;
							}
						}
						/*If the lecturer is available, we schedule the 
                        lecture*/
						if (not_found_hours != 1) {
							for (duration_counter = 0; duration_counter < class_duration; duration_counter++) {
								/*If we overlap with someone else's lecture,
                                we can't schedule the lecture.We delete any
                                allocated timeslots*/
								if (classroom_info[i].course_ptr[hours + duration_counter][days] != NULL) {
									for (stopped_halfway = 0; stopped_halfway < duration_counter; stopped_halfway++) {
										classroom_info[i].course_ptr[hours + stopped_halfway][days] = NULL;
									}
									break;
								}
								classroom_info[i].course_ptr[hours + duration_counter][days] = subject_ptr;
							}
							if (stopped_halfway == 0) {
								return(i);
							}
							stopped_halfway = 0;	
						}
						not_found_hours = 0;
					}
				}
			}
		}
	}

	return(-1);
}

/*Prints classroom's capacity and
reserved timeslots (or lack thereof)*/
void print_classroom_schedule (classroomT *classroom_ptr) {
	int i = 0, day_hour = 0, j;
	char weekdays[5][4] = { {"MON"},
							{"TUE"},
							{"WED"},
							{"THU"},
							{"FRI"} };

	printf("\n[%d]\n", classroom_ptr->capacity);
	printf("      ");
	for (i = 0; i < WORKING_DAYS; i++) {
		printf(" %s", weekdays[i]);
	}
	printf("\n");

	for (i = 0; i < WORKING_HOURS; i++) {
		day_hour = i + 10;
		printf("%2d:00  ", day_hour);
		for (j = 0; j < WORKING_DAYS; j++) {
			if (classroom_ptr->course_ptr[i][j] != NULL) {
				printf("%-4d", classroom_ptr->course_ptr[i][j]->subject);
			}
			else {
				printf(" -  ");
			}
		}
		printf("\n");
		day_hour = 0;
	}
}

/*Prints the weekly schedule for every classroom*/
void print_weekly_schedule (classroomT classroom_info[]) {
	int i;

	for (i = 0; i < MAX_ROOMS; i++) {
		if (classroom_info[i].capacity == 0) {
			continue;
		}
		print_classroom_schedule(&classroom_info[i]);
	}
}

/*Deletes a course and any lectures tied to it*/
int delete_lecture (courseT courses[], int subject_code, classroomT classroom_info[]) {
	int i, j;
	int classroom_counter, rows, columns;

	for (i = 0; i < MAX_COURSES; i++) {
		if (courses[i].subject == 0) {
			continue;
		}
		else if (courses[i].subject == subject_code) {
			/*First loop finds any scheduled lectures and deletes them*/
			for (classroom_counter = 0; classroom_counter < MAX_ROOMS; classroom_counter++) {
				if (classroom_info[classroom_counter].capacity == 0) {
					continue;
				}
				for (columns = 0; columns < WORKING_DAYS; columns++) {
					for (rows = 0; rows < WORKING_HOURS; rows++) {
						if ((classroom_info[classroom_counter].course_ptr[rows][columns] != NULL) && (classroom_info[classroom_counter].course_ptr[rows][columns]->subject == subject_code)) {
							while ((rows != WORKING_HOURS) && (classroom_info[classroom_counter].course_ptr[rows][columns] != NULL) && (classroom_info[classroom_counter].course_ptr[rows][columns]->subject == subject_code)) {
								classroom_info[classroom_counter].course_ptr[rows][columns] = NULL;
								rows++;
							}
							rows--;
						}
					}
				}
			}
			/*Second loop deletes the course from array of courses*/
			for (i = 0; i < MAX_COURSES; i++) {
				if (courses[i].subject == 0) {
					continue;
				}
				else {
					if (courses[i].subject == subject_code) {
						courses[i].subject = 0;
						for (j = 0; courses[i].professor[j] != '\0'; j++) {
							courses[i].professor[j] = '\0';
						}
						courses[i].student_num = 0;
					}
				}
			}
			return(1);
		}
	}

	return(0);
}