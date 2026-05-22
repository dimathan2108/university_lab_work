/*Program that takes a text input and stores unique words. Uses pointers to
show every word, unique or not. Based on what the user inputs in the terminal
before program execution, it can print the text, draw histogram showing amount
of times each word appeared, or print the text with the synonym of each word
next to it when it.
 * ONOMATEPWNYMO: DIMITRIS ATHANASIOU
 * AEM: 03452
 */

#include "hw2.h"
#include<stdio.h>
#include<ctype.h>
#include<string.h>

int main(int argc, char* argv[]) {
	init_stack_size(MAX_WORDS, MAX_WORD_LEN, MAX_SYNONYMS);
	return hw2_main(argc, argv);
}

void textpointer_assignment (char text_words[][MAX_WORD_LEN], char *textwords_ptr[][2]);
void text_print (char *textwords_ptr[][2], int linelen);
void histogram_wordcount (char *textwords_ptr[][2], int word_count[]);
void histogram_print (char textwords[][MAX_WORD_LEN], int word_count[]);
void synonym_words (char *textwords_ptr[][2], char synonym_text[][MAX_WORD_LEN*2]);

/*Main function that uses the 5 functions defined above. It takes various
command line arguments-parameters that decide what the program will do*/
int hw2_main(int argc, char* argv[]) {
	int i, argv_incorrect = 0, syn_file = 0; /*Counters for argument detection*/
	char h[] = "-h", r[] = "-r", p[] = "-p"; /*These are the parameters allowed*/
	char words[MAX_WORDS][MAX_WORD_LEN] = {{'\0'}, {'\0'}};
	char *words_ptr[MAX_WORDS][2] = {{NULL}, {NULL}};
	int word_appearances[MAX_WORDS] = {0};
	char synonyms[MAX_SYNONYMS][MAX_WORD_LEN*2] = {{'\0'} , {'\0'}};
	char *filepointer;	

	/*Checks every argument given. Detector is triggered when a wrong argument
	is passed. Exception with the argument after "-r", we assume it's a file
	name*/
	for (i = 1; i < argc; i++) {
		if ((strcmp(argv[i], h) == 0) || (strcmp(argv[i], r) == 0) || (strcmp(argv[i], p) == 0)) {
			if ((strcmp(argv[i], r) == 0))
				syn_file = 1;
		}
		else {
			if (syn_file == 1) {
				syn_file--;
				continue;
			}
			argv_incorrect = 1;
		}
	}

	if (argc == 1 || argc > 5 || argv_incorrect == 1) {
		printf("Incorrect command-line arguments!\n");
		return(0);
	}

	textpointer_assignment(words, words_ptr);
	for (i = 1; i < argc; i++) {
		if (strcmp(argv[i],h) == 0) {
			histogram_wordcount(words_ptr, word_appearances);
			histogram_print(words, word_appearances);
			break;
		}
	}

	for (i = 1; i < argc; i++) {
		if (strcmp(argv[i],p) == 0) {
			for (i = 1; i < argc; i++) {
				if (strcmp(argv[i],r) == 0) {
					filepointer = argv[i + 1];
					read_synonyms(filepointer, synonyms, MAX_SYNONYMS);
					synonym_words(words_ptr, synonyms);
					break;
				}
			}
            text_print(words_ptr, MAX_LINE_LEN);
			break;
		}
	}

	return (0);
}

/*Function that takes a text input and uses pointers to point to each word. 
Pointers and words are stored in their respective two-dimensional arrays*/
void textpointer_assignment (char text_words[][MAX_WORD_LEN], char *textwords_ptr[][2]) {
	int i = 0, j = 0, k = 0, repetitions = 0, ret, temp = 0;
	char format_string[20];

	sprintf(format_string, "%%%ds", MAX_WORD_LEN - 1);
	for (repetitions = 0; repetitions < MAX_WORDS; repetitions++, i++) {

		ret = scanf(format_string, text_words[i]);
		if (ret == EOF) {
			break;
		}

		j = 0;
		while (text_words[i][j] != '\0') {
			text_words[i][j] = tolower(text_words[i][j]);
			j++;
		}

		/*Pointer array assignment*/
		textwords_ptr[repetitions][0] = &text_words[i][0];
		for (k = 0; k < i; k++) {
			if (strcmp(text_words[i], text_words[k]) == 0) {
				textwords_ptr[repetitions][0] = &text_words[k][0];
				temp = 1;
				break;				
			}
		}
		/*If we encountered the same word, it can't appear twice in the array*/
		if (temp == 1) {
			for (j = 0; text_words[i][j] != '\0'; j++) {
				text_words[i][j] = '\0';
			}
			i--;
			temp--;
		}
	}		
}

/*Prints the text using the pointer array defined before*/
void text_print (char *textwords_ptr[][2], int linelen) {
	int i = 0, first_capital, capital_check = 0;
	unsigned long int temp_len = 0; /*Word length counter to change lines*/
	int syn_print = 0, syn_check = 0;

	printf("\n");
	/*Taking care of the first letter in the text which needs to be capital*/
	*textwords_ptr[0][0] = toupper (*textwords_ptr[0][0]);
	if (textwords_ptr[0][1] != NULL) {
		*textwords_ptr[0][1] = toupper (*textwords_ptr[0][1]);
	}
	first_capital = 1;

	/*During each loop that prints a new word in the text (not synonym) we
	check if it has one with a detector trigger. We'll stay on the same row
	in the pointer array, but move one spot to the right where the synonym is
	adjusting the code with a condition and following the same printing rules*/
	while ((textwords_ptr[i][0] != NULL) && (i < MAX_WORDS)) {
		/*Reverting the first word in case it reappears*/
		if (first_capital == 1 && i > 0) {
			*textwords_ptr[0][0] = tolower (*textwords_ptr[0][0]);
		}
		/*Capital letter at start of new sentence*/
		if (capital_check == 1) {
			if (textwords_ptr[i][1] != NULL) {
				*textwords_ptr[i][1] = toupper (*textwords_ptr[i][1]);
			}
			*textwords_ptr[i][0] = toupper(*textwords_ptr[i][0]);
			capital_check--;
		}

		/*Checking if we need to swap lines*/
		(syn_check == 0) ? temp_len += (strlen(textwords_ptr[i][0]) + 1) : (temp_len += (strlen(textwords_ptr[i][1]) + 3));
		if ((temp_len - 1 > linelen) && (syn_check == 0)) {
			printf("\n%s", textwords_ptr[i][0]);
			*textwords_ptr[i][0] = tolower(*textwords_ptr[i][0]);
			temp_len = strlen(textwords_ptr[i][0]) + 1;
		}
		else if ((temp_len - 1 > linelen) && (syn_check == 1)) {
			printf("\n(%s)", textwords_ptr[i][1]);
			*textwords_ptr[i][1] = tolower(*textwords_ptr[i][1]);
			temp_len = strlen(textwords_ptr[i][1]) + 3;
			syn_print = 1;
		}
		else {
			/*First word printed without space before it*/
			if (syn_check == 0) {
				(i == 0) ? printf("%s", textwords_ptr[i][0]) : printf(" %s", textwords_ptr[i][0]);
			}
			if (syn_check == 1) {
				printf(" (%s)", textwords_ptr[i][1]);
				syn_print = 1;
				*textwords_ptr[i][1] = tolower(*textwords_ptr[i][1]);
			}
			*textwords_ptr[i][0] = tolower(*textwords_ptr[i][0]);
			/*Checking if the next word needs to start with capital letter 
			with detector which will be used in the next loop*/
			if (((strcmp(textwords_ptr[i][0], ".") == 0) ||  (strcmp(textwords_ptr[i][0], "!") == 0) || (strcmp(textwords_ptr[i][0], "?")) == 0) && (i < MAX_WORDS - 1)) {
				if (textwords_ptr[i + 1][0] !=  NULL) {
					capital_check = 1;
				}
			}
		}

		if (textwords_ptr[i][1] != NULL) {
			syn_check = 1;
			if (syn_print == 0) {
				i--;
			}
			else {
				syn_print--;
				syn_check--;
			}
		}
		i++;	
	}
	printf("\n");
}

/*Function for histogram that saves amount of times each word 
appeared in the text*/
void histogram_wordcount (char *textwords_ptr[][2], int word_count[]) {
	int i = 0, k = 0, repetitions;
	int temp_array[MAX_WORDS] = {0};

	/*We iterate through the array and look for the same pointers, counting 
	how many times each appeared. This shows us the amount of times each word
	appears. We do this for every pointer in the array(different or not). 
	We want to match the position of the word_count array with that of the 
	words array. So we put a detector to see if we are on a pointer that's 
	pointing to a new word or not and we decide if we increase the position
	on the counter array*/
	for (repetitions = 0; ((repetitions < MAX_WORDS) && (textwords_ptr[repetitions][0] != NULL)); repetitions++, i++) {
		for (k = 0; ((k < MAX_WORDS) && (textwords_ptr[k][0] != NULL)); k++) {
			if (textwords_ptr[repetitions][0] == textwords_ptr[k][0]) {
				if (k < repetitions) {
					i--;
					break;
				}
				else {
					temp_array[i]++;
				}
			}
		}
	}

	for (i = 0; temp_array[i] != 0; i++) {
		word_count[i] = temp_array[i];
	}
}

/*Function that prints histogram*/
void histogram_print (char textwords[][MAX_WORD_LEN], int word_count[]) {
	int i = 0, j = 0;
	int thousands, hundreds, dozens, ones;

	while ((textwords[i][0] != '\0') && (i < MAX_WORDS)) {
		for (j = 0; j < (MAX_WORD_LEN - strlen(textwords[i])); j++) {
			printf(" ");
		}
		printf("%s: ", textwords[i]);

		/*Printing for thousands/removing them*/
		for (thousands = 1000; thousands <= word_count[i]; thousands += 1000) {
			printf("$");
		}
		if (thousands > 1000) {
			word_count[i] -= (thousands - 1000);
		}

		/*Printing for hundreds/removing them*/
		for (hundreds = 100; hundreds <= word_count[i]; hundreds += 100) {
			printf("#");
		}
		if (hundreds > 100) {
			word_count[i] -= (hundreds - 100);
		}

		/*Printing for dozens/removing them*/
		for (dozens = 10; dozens <= word_count[i]; dozens += 10) {
			printf("@");
		}
		if (dozens > 10) {
			word_count[i] -= (dozens - 10);
		}

		/*Printing for ones*/
		for (ones = 1; ones <= word_count[i]; ones++) {
			printf("*");
		}
		printf("\n");
		i++;
	}
}

void synonym_words (char *textwords_ptr[][2], char synonym_text[][MAX_WORD_LEN*2]) {
	int i, repetitions;
	unsigned long int str_length[MAX_WORDS] = {0};

	for (i = 0; ((i < MAX_SYNONYMS) && (synonym_text[i][0] != '\0')); i++) {
		str_length[i] = strlen (synonym_text[i]);
	}
	i = 0;

	/*We take each pointer and check if it has a synonym. If it does, using the
	previous strlen number we position ourselves to the spot where the synonym
	string is and assign it accordingly*/
	for (repetitions = 0; ((repetitions < MAX_WORDS) && (textwords_ptr[repetitions][0] != NULL)); repetitions++) {
		for (i = 0; ((i < MAX_SYNONYMS) && (synonym_text[i][0] != '\0')); i++) {
			if (strcmp (textwords_ptr[repetitions][0], synonym_text[i]) == 0) {
				textwords_ptr[repetitions][1] = &synonym_text[i][str_length[i] + 1];
				break;
			}
		}
	}
}

