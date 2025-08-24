/*
	
	1. Write a text line from the user.
	2. Retrieve the start and end indices of all words from the input text.
	   (a word is a sequence of non-space characters separated by whitespace characters.)
		- Mark the start and end of each word by '[' and ']' in the next line

	ex)
			input a text: Welcome to HGU!   Nice to see you!			// input text
			              [      ][ ][   ]  [   ][ ][  ][   ]			// start and end indices of each words

	Use the isspace() function to decide whether a character is whitespace or not.

	Compile command: gcc hw1_2.c
	
	Execution command: ./a.out

*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_TEXT 256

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
	bool Wording = false;
	for(int i = 0; i <= len; i++){
		if(isspace(text[i])&&Wording){
			pt_str[pt_index] = ']';
			Wording = false;
			}
		else if(!isspace(text[i]) && !Wording){
			pt_str[pt_index] = '[';
			Wording = true;
			}
		else
			pt_str[pt_index] = ' ';
		pt_index++;
	}
	char *empty_prompt = "              ";
	printf("%s%s", empty_prompt, pt_str);

	putchar('\n');
	printf("Bye!\n");

	return 0;
}

