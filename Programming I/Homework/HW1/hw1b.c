/*Decodes voter information and after various calculations stores both candidate and voter statistics. Features a function menu that allows the user
to check different information.
 * ONOMATEPWNYMO: DIMITRIS ATHANASIOU
 * AEM: 03452
 */
#include"hw1.h"
#include<stdio.h>

int main (int argc, char *argv[]) {
	unsigned short int voter_info[MAX_VOTERS][3] = {{0}, {0}}; /*First column = age, second = gender, third = the candidate number they voted for*/
	unsigned int candidate_stats[NUM_CANDIDATES][3] = {{0}, {0}}; /*First column = votes by men, second = by women, third = by other*/
	int voter_age[4] = {0}; /*Includes 4 age brackets for the voters: 1st element=18-29, 2nd = 30 - 44, 3rd = 45 -59, 4th = 60+*/
	int i, num_vote = 0, row_amount, l = 0; /* l is a counter, more below*/
	unsigned short int coded_info, mask1 = 0x0001, mask2 = 0x0001; 
	unsigned short int temp_age = 0x0000, temp_gender = 0x0000, temp_cand = 0x0000, k_mask, k, x; /*Variables for our decoding purposes. k_mask, k, x are for candidate decoding*/
	unsigned int candidates[3][7] = {{0}, {0}}, total_votes[7]; /*First array here: has 7 columns = amount of candidates. Each column = 1st elem is men votes, 2nd women, 3rd other. Second array: total amount of votes for each candidate*/
	int most_votes, elected_cand;
	unsigned int most_men = 0, most_women = 0, most_other = 0;
	unsigned int men_cand, women_cand, other_cand;
	char menu_choice;

    for (i = 0; i < MAX_VOTERS; i++) {
		/*l counter is used to "remember" how many times the vote was invalidated. This is to help simplify the code and keep us in the same row*/
		i = i - l;
		l = 0;
		mask1 = 0x0001;
		mask2 = 0x0001;
		num_vote = 0;
        printf("Enter voter info:\n");
        scanf("%hu", &coded_info);

        if (coded_info == 0) {
            break;
        }
		/*Note: temp variables are used to determine if the vote is valid, instead of storing right away in the array*/
        /*Decoding age*/
        temp_age = coded_info >> 9;
		if (temp_age < 18) {
			printf("Invalid age %hu.\n", temp_age);
			l++;
			i++;
		}

        /*Decoding gender*/
        mask1 = mask1 << 8;
        mask2 = mask2 << 7;
        temp_gender = coded_info;
        temp_gender &= (mask1 + mask2);
        temp_gender = temp_gender >> 7;
		if (temp_gender == 0) {
			printf("Invalid gender.\n");
			l++;
			i++;
		}

		/*Decoding candidate to check for vote validity*/
		temp_cand = coded_info << 9;
        temp_cand = temp_cand >> 9;
		for (k = 0; k < 7; k++) {
			k_mask = 0x0001;
			k_mask = k_mask << k;
			x = k_mask & temp_cand;
			if (x == k_mask) {
				num_vote++;
			}
		}
		if (num_vote > 1) {
			printf("Invalid votes %d.\n", num_vote);
			l++;
			i++;
		}
		
		/*Checking for invalid vote for any reason*/
		if (temp_gender == 0 || temp_age < 18 || num_vote > 1) {
			/*Subtraction of 'i' is to nullify the addition at the end of the loop. So e.g if 'l' became 3 in this loop, 'i' was increased by 3.
			At the start of the next loop we'll be back in the same row as intended, since the vote was invalidated*/
			i--;
			continue;
		}

		/*If the vote wasn't invalid, but no candidate was chosen either, since we can't assign value 0, we choose just outside of the numbers allowed*/
		if (num_vote == 0) {
			voter_info[i][0] = temp_age;
			voter_info[i][1] = temp_gender;
			voter_info[i][2] = 7;
			continue;
		}

		/*Decoding valid vote and assigning it appropriately*/
        for (k = 0; k < 7; k++) {
			k_mask = 0x0001;
            k_mask = k_mask << k;
            x = temp_cand & k_mask;
			/*When a vote is given to a candidate, we translate it to its decimal representation. We also check which gender voted and store that information as well*/
            if (x == k_mask) {
				temp_cand = k;
				if (temp_gender == 1) {
					candidates[0][k]++;
				}
				if (temp_gender == 2) {
					candidates[1][k]++;
				}
				if (temp_gender == 3) {
					candidates[2][k]++;
				}
        	}
		}

		voter_info[i][0] = temp_age;
		voter_info[i][1] = temp_gender;
		voter_info[i][2] = temp_cand;
	}

	/*Saving the amount of people who voted in case it's less than max voters*/
	row_amount = i;

	/*Calculates total votes of each candidate by adding up the votes of each gender*/
	for (k = 0; k < 7; k++) {
		total_votes[k] = candidates[0][k] + candidates[1][k] + candidates[2][k];
	}

	/*Standard algorithm to iterate through an array and identify the max element. We then use that to identify the candidate,
	stopping at the first one in case of a tie*/
	most_votes = total_votes[0];
	for (k = 0; k < 7; k++) {
		if (total_votes[k] > most_votes) {
			most_votes = total_votes[k];
		}
	}
	for (k = 0; k < 7; k++) {
		if (most_votes == total_votes[k]) {
			elected_cand = k;
			break;
		}
	}
	
	/*Assigns votes by gender to the appropriate array*/
	for (k = 0; k < 7; k++) {
		candidate_stats[k][0] = candidates[0][k];
		candidate_stats[k][1] = candidates[1][k];
		candidate_stats[k][2] = candidates[2][k];
	}

	/*Same algorithm as before, this time to determine the candidates with most men/women/other voters*/
	most_men = candidate_stats[0][0];
	most_women = candidate_stats[0][1];
	most_other = candidate_stats [0][2];
	for (k = 0; k < 7; k++) {
		if (candidate_stats[k][0] > most_men) {
			most_men = candidate_stats[k][0];
		}
		if (candidate_stats[k][1] > most_women) {
			most_women = candidate_stats[k][1];
		}
		if (candidate_stats[k][2] > most_other) {
			most_other = candidate_stats[k][2];
		}
	}
	/*Candidates with most men/women/other voters*/
	for (k = 0; k < 7; k++) {
		if (most_men == candidate_stats[k][0]) {
			men_cand = k;
			break;
		}
	}
	for (k = 0; k < 7; k++) {
		if (most_women == candidate_stats[k][1]) {
			women_cand = k;
			break;
		}
	}
	for (k = 0; k < 7; k++) {
		if (most_other == candidate_stats[k][2]) {
			other_cand = k;
			break;
		}
	}

	/*Splitting the voters based on their age*/
	for (i = 0; i < row_amount; i++) {
		if (voter_info[i][0] >= 18 && voter_info[i][0] <= 29) {
			voter_age[0]++;
		}
		else if (voter_info[i][0] >= 30 && voter_info[i][0] <= 44) {
			voter_age[1]++;
		}
		else if (voter_info[i][0] >= 45 && voter_info[i][0] <= 59) {
			voter_age[2]++;
		}
		else if (voter_info[i][0] >= 60) {
			voter_age[3]++;
		}
	}

	/*Menu functions*/
	while (1) {
		printf("\n##\n");
		printf("[P/p] Print voter info\n");
		printf("[C/c] Print candidate info\n");
		printf("[W/w] Print winner\n");
		printf("[G/g] Print choice by gender\n");
		printf("[A/a] Print ages\n");
		printf("[Q/q] Quit\n");
		scanf(" %c", &menu_choice);

		/*Prints voter info*/
		if (menu_choice == 'P' || menu_choice == 'p') {
			for (i = 0; i < row_amount; i++) {
				printf("%3d: %3hu", i, voter_info[i][0]);
				if (voter_info[i][1] == 1) {
					printf(" M");
				}
				if (voter_info[i][1] == 2) {
					printf(" F");
				}
				if (voter_info[i][1] == 3) {
					printf(" O");
				}
				if (voter_info[i][2] == 7) {
					printf(" -");
				}
				if (voter_info[i][2] < 7) {
					printf(" %hu", voter_info[i][2]);
				}
				printf("\n");
			}
		}
		/*Prints candidate info*/
		else if (menu_choice == 'C' || menu_choice == 'c') {
			for (k = 0; k < 7; k++) {
			printf("%3d: %3u %3u %3u\n", k, candidate_stats[k][0], candidate_stats[k][1], candidate_stats[k][2]);
			}
		}
		/*Prints winner candidate info*/
		else if (menu_choice == 'W' || menu_choice == 'w') {
				printf("%d: %d\n", elected_cand, most_votes);
		}
		/*Prints most voted candidates by each gender*/
		else if (menu_choice == 'G' || menu_choice == 'g') {
			printf("M: %u (%u)\n", men_cand, most_men);
			printf("F: %u (%u)\n", women_cand, most_women);
			printf("O: %u (%u)\n", other_cand, most_other);
		}
		/*Prints voter age groups*/
		else if (menu_choice == 'A' || menu_choice == 'a') {
			printf("[18-29]: %d\n", voter_age[0]);
			printf("[30-44]: %d\n", voter_age[1]);
			printf("[45-59]: %d\n", voter_age[2]);
			printf("[60-127]: %d\n", voter_age[3]);
		}
		/*Quits program*/
		else if (menu_choice == 'Q' || menu_choice == 'q') {
			break;
		}
		/*Checks for invalid menu choice*/
		else {
			printf("Error. Invalid option.\n");
		}
	}

	return (0);
}
