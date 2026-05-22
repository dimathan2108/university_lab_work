/*Stores results and statistics of a multiple choice test examination. Given a defined number of questions and their specific answers,
student answers are taken and the result statistics are stored. A function menu allows the user to see the available information.
 * ONOMATEPWNYMO: DIMITRIS ATHANASIOU
 * AEM: 03452
 */
#include<math.h>
#include"hw1.h"
#include<stdio.h>

int main (int argc, char *argv[]) {
	double student_stats[NUM_STUDENTS][3]= {{0}, {0}}; /*Each row: 1st element=number of correct answers, 2nd=wrong answers, 3rd=grade*/
	int num_choices, max_choice, i, j;
	char answer_key[NUM_QUESTIONS], student_ans[NUM_STUDENTS][NUM_QUESTIONS]; /*Supplementary arrays to help us link student answers to the right answer*/
	double grade_penalty, student_grade;
	double average_grade = 0, sum = 0, standard_deviation, square_num, s_num, m_num; /*Variables for average grade and standard deviation calculations*/
	int grade_range[10] = {0};
	char menu_choice;
	int low, high, range_sum = 0; /*Needed to calculate the amount of students in a certain grade range. range_sum collects the students in each [x,x+1) cell*/
	int index1, index2;
	int non_ans, typecast1, typecast2; /*Typecast variables are to store the student_stats elements which are doubles as an int type, before calling function*/
	int k; /*Counter for asterisk printing in histogram*/

	/*Part one: user inputs*/

	do {
		printf("Enter number of choices:\n");
		scanf(" %d", &num_choices);
	}
	while (num_choices <= 1 || num_choices > 26);

	max_choice = 0x40 + num_choices;
	printf("Max choice: '%c'\n", max_choice);

	printf("Enter answer key:\n");
	for (i = 0; i < NUM_QUESTIONS; i++) {
		scanf(" %c", &answer_key[i]);
		if (answer_key[i] < 0x41 || answer_key[i] > max_choice) {
			printf("Error. Enter value A-%c:\n", max_choice);
			i--;
		}
	}

	printf("Enter wrong answer penalty:\n");
	while (1) {
		scanf(" %lf", &grade_penalty);
		if (grade_penalty > 0) {
			printf("Error. Enter non-positive value:\n");
		}
		else {
			break;
		}
	}

	/*In this loop we are taking the student answers and storing them in a student answer array, with amount of columns = amount of answers and 
	amount of rows = amount of students. As we fill each row, we check if the student answer matches the answer key. Depending on the result we 
	store that in the necessary spot in the student stats array*/
	for (i = 0; i < NUM_STUDENTS; i++) {
		printf("Enter student answers:\n");
		for (j = 0; j < NUM_QUESTIONS; j++) {
			scanf(" %c", &student_ans[i][j]);
			if (student_ans[i][j] == answer_key[j]) {
				student_stats[i][0]++;
			}
			if (student_ans[i][j] != answer_key[j] && (student_ans[i][j] >= 0x41) && (student_ans[i][j] <= max_choice)) {
				student_stats[i][1]++;
			}
			if ((student_ans[i][j] < 0x41 || student_ans[i][j] > max_choice) && student_ans[i][j] != 0x2D) {
				printf("Error. Enter valid answer:\n");
				j--;
			}
		}
	}

	/*Part two: Calculations*/

	/*Grade calculation*/
	for (i = 0; i < NUM_STUDENTS; i++) {
		m_num = ((((student_stats[i][0]) + (student_stats[i][1])*(grade_penalty))/NUM_QUESTIONS) * 10);
		(m_num > 0) ? (student_grade = m_num) : (student_grade = 0);
		student_stats[i][2] = student_grade;
	}

	/*Average student grade calculation*/
	for (i = 0; i < NUM_STUDENTS; i++) {
		average_grade += student_stats[i][2];
	}
	average_grade = average_grade / NUM_STUDENTS;

	/*Standard deviation calculation*/
	for (i = 0; i < NUM_STUDENTS; i++) {
		s_num = student_stats[i][2] - average_grade;
		square_num = pow(s_num, 2);
		sum += square_num;
	}
	standard_deviation = sqrt(sum / NUM_STUDENTS);

	/*Calculates the amount of students in each grade range from 0 to 10, stores them in an array of 10 elements*/
	for (i = 0; i < NUM_STUDENTS; i++) {
		if (student_stats[i][2] >= 0 && student_stats[i][2] < 1) {
			grade_range[0]++;
		}
		else if (student_stats[i][2] >= 1 && student_stats[i][2] < 2) {
			grade_range[1]++;
		}
		else if (student_stats[i][2] >= 2 && student_stats[i][2] < 3) {
			grade_range[2]++;
		}
		else if (student_stats[i][2] >= 3 && student_stats[i][2] < 4) {
			grade_range[3]++;
		}
		else if (student_stats[i][2] >= 4 && student_stats[i][2] < 5) {
			grade_range[4]++;
		}
		else if (student_stats[i][2] >= 5 && student_stats[i][2] < 6) {
			grade_range[5]++;
		}
		else if (student_stats[i][2] >= 6 && student_stats[i][2] < 7) {
			grade_range[6]++;
		}
		else if (student_stats[i][2] >= 7 && student_stats[i][2] < 8) {
			grade_range[7]++;
		}
		else if (student_stats[i][2] >= 8 && student_stats[i][2] < 9) {
			grade_range[8]++;
		}
		else if (student_stats[i][2] >= 9 && student_stats[i][2] <= 10) {
			grade_range[9]++;
		}
	}

	/*Part three: menu functions*/

	while (1) {
		printf("\n");
		printf("[M/m] Print mean\n");
		printf("[S/s] Print standard deviation\n");
		printf("[G/g] Print grade range\n");
		printf("[I/i] Print student info in range\n");
		printf("[H/h] Draw histogram\n");
		printf("[Q/q] Quit\n");
		scanf(" %c", &menu_choice);

		/*Quits program*/
		if (menu_choice == 'Q' || menu_choice == 'q') {
			break;
		}
		/*Prints mean*/
		else if (menu_choice == 'M' || menu_choice == 'm') {
			printf("%.2lf", average_grade);
			printf("\n##\n");
		}
		/*Prints standard deviation*/
		else if (menu_choice == 'S' || menu_choice == 's') {
			printf("%.2lf", standard_deviation);
			printf("\n##\n");
		}
		/*Prints grade range*/
		else if (menu_choice == 'G' || menu_choice == 'g') {
			do {
				printf("Enter grade range:\n");
				scanf(" %d-%d", &low, &high);
			}
			while (low < 0 || high < 0 || high > 10 || low >= high);

			for (i = low; (i >= low && i < high); i++) {
					range_sum += grade_range[i];
				}
				printf("%d", range_sum);
				printf("\n##\n");
				range_sum = 0;
		}
		/*Prints student info*/
		else if (menu_choice == 'I' || menu_choice == 'i') {
			do {
				printf("Enter index range:\n");
				scanf(" %d-%d", &index1, &index2);
			}
			while (index1 < 0 || index1 > index2 || index2 > NUM_STUDENTS - 1);
					for (i = index1; (i >= index1 && i <= index2); i++) {
						typecast1 = student_stats[i][0];
						typecast2 = student_stats[i][1];
						non_ans = NUM_QUESTIONS - typecast1 - typecast2;
						printf("%03d:%4d,%4d,%4d,%6.2lf\n", i, typecast1, typecast2, non_ans, student_stats[i][2]);
					}
			printf("\n##\n");
		}
		/*Prints histogram, accounting for number of students exceeding 100.*/
		else if (menu_choice == 'H' || menu_choice == 'h') {
			for (i = 0, j = 1; i < 10; i++,j++) {
				(i == 9) ? printf("[%2d,%2d]: ", i, j) : printf("[%2d,%2d): ", i, j);
				if (NUM_STUDENTS <= 100) {
					for (k = 0; k < grade_range[i]; k++) {
					printf("*");
					}
				}
				else if (NUM_STUDENTS > 100) {
					for (k = 10; k < grade_range[i]; k += 10) {
					printf("*");
					}
				}
				printf("\n");
			}
			printf("\n##\n");
		}
		/*Prints error message in case of wrong user input*/
		else {
			printf("Error. Invalid option.\n");
		}
	}

	return (0);
}
