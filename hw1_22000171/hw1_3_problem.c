/*
	
	1. Write a text line from the user.
	2. Retrieve all words from the input text.
	   (a word is a sequence of non-space characters separated by whitespace characters.)
		- Mark the start and end of each word by '[' and ']' in the next line.
		- Store all words in an array of structures 'words'.
	3. Display all words in the array 'words'.

	ex)
			input a text: Welcome to HGU!   Nice to see you!			// input text
			              [      ][ ][   ]  [   ][ ][  ][   ]			// start and end indices of each words

			words[0] = (0, 7, Welcome)
            words[1] = (8, 10, to)
            words[2] = (11, 15, HGU!)
            words[3] = (18, 22, Nice)
            words[4] = (23, 25, to)
            words[5] = (26, 29, see)
            words[6] = (30, 34, you!)


	Use the isspace() function to decide whether a character is whitespace or not.

	Compile command: gcc hw1_3.c
	
	Execution command: ./a.out

*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_TEXT 256
#define MAX_LEN 128
#define SIZE 512

typedef struct {
	int start, end;			// the start and end indices of the word
	char substr[MAX_LEN];	// substring (word)
} Substring;

Substring words[SIZE];	 	// array of structures to store words
int no_word = 0;			// the number of words

int main()
{
	char *prompt = "input a text: ";
	int prompt_len = strlen(prompt);

	// read a text line
	char text[MAX_TEXT] = "";
	printf("%s", prompt);
	fgets(text, MAX_TEXT, stdin);
	int len = strlen(text) - 1;
	text[len] = ' ';

	char pt_str[MAX_TEXT] = "";
	int pt_index = 0;
	int word_index = 0;
	int sub_index = 0;
	bool Wording = false;
	for(int i = 0; i <= len; i++){
		if(isspace(text[i]) && Wording){
			pt_str[pt_index] = ']';
			Wording = false;
			words[word_index].end = i;
			word_index++;
			sub_index = 0;
			}
		else if(!isspace(text[i]) && !Wording){
			pt_str[pt_index] = '[';
			Wording = true;
			words[word_index].start = i;
			words[word_index].substr[sub_index] = text[i];
			sub_index++;
			}
		else{
			pt_str[pt_index] = ' ';
			words[word_index].substr[sub_index] = text[i];
			sub_index++;
			}
		pt_index++;
	}
	no_word = word_index;
	char empty_prompt[MAX_TEXT] = "";
	for(int i = 0; i < prompt_len; i++){
		empty_prompt[i] = ' ';
	}
	printf("%s%s", empty_prompt, pt_str);	

	// DO NOT modify the following four lines
	putchar('\n');
	putchar('\n');
	for(int i = 0; i < no_word; i++)
		printf("words[%d] = (%d, %d, %s)\n", i, words[i].start, words[i].end, words[i].substr);

	printf("Bye!\n");

	return 0;

	//when make function start and end indices of each words, using information word's start and end.

	//put '\0' when the end word
}

