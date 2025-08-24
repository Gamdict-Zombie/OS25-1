/*
	Comment to Hwang_Ju_Sung:
	-Line 47-54: Instead of repeating similar logic after the for loop, it would be better to modify the loop condition to <= and handle the final case inside the loop.
	-Line 32,35: You should check if i == 0 to avoid out-of-range errors when comparing the current and previous characters. To simplify the word-start detection logic, consider introducing a wording flag that tracks whether you are inside a word. Using this with isspace can help streamline the condition.

	Comment to Park_Tea_Ju:
	-Line 72: i <= strlen(text) is cleaner and avoids recalculating +1 in every loop iteration.
	-Line 83-83: Assign end = i before i++ to avoid using i - 1.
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
	bool Wording = false;
	//previous code
	/*int word_index = 0;
	int sub_index = 0;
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
	no_word = word_index;*/
	//updated code
	int start = 0;
    for(int i = 0; i <= len; i++){
    	if(isspace(text[i]) && Wording){
        	pt_str[pt_index] = ']';
            Wording = false; 
            words[no_word].end = i;
			strncpy(words[no_word].substr, &text[start], i-start);
			words[no_word].substr[i-start]='\0';
            no_word++;
            }
        else if(!isspace(text[i]) && !Wording){
            pt_str[pt_index] = '[';
            Wording = true;
            words[no_word].start = i;
			start = i;
            }
        else{
            pt_str[pt_index] = ' ';
		 }
		 pt_index++;
    }  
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
}

