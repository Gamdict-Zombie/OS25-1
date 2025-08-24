#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#include "Console.h"


#define DEBUG			// comment out this line after completion


#define TRUE 1
#define FALSE 0

void DropWord(char *word, int idx, int no_word, int width, int height);
void Erase(int sx, int sy, int len);

int main(int argc, char *argv[])
{
	if(argc == 1){
		printf("Usage: %s <word1> <word2> ...\n", argv[0]);
		return 0;
	}

	clrscr();

	int screen_width = getWindowWidth();
	int screen_height = getWindowHeight() - 3;

	gotoxy(1, screen_height + 1);
	printf("screen size = %dx%d.\n", screen_width, screen_height);

#ifndef	DEBUG
	EnableCursor(FALSE);
#endif	//	DEBUG

	// write your code here and do not modify other parts

    for(int i = 1 ; i < argc ; i++) { 
	    pid_t child_pid = fork();
		// Comments of 이희준 : child_pid를 0의 경우만 다루지 말고 음수가 되었을 경우의 에러 처리를 해주어야할거 같습니다.
		if(child_pid == 0) {
		    DropWord(argv[i], i, argc - 1, screen_width, screen_height);
		    break;
		}
		else if(child_pid < 0) { // New Code
		    fprintf(stderr, "Fork Error\n");
			return 0;
		}
		usleep(1000000);
	}

	for(int i = 0 ; i < argc ; i++) {
	    wait(NULL);
	}

	gotoxy(1, screen_height + 2);
	printf("Bye!\n");

#ifndef	DEBUG
	EnableCursor(TRUE);
#endif	//	DEBUG

	return 0;
}

void DropWord(char *word, int idx, int no_word, int width, int height)
// drops a word from top to bottom.
// read the code to understand the parameters
{
	int len = strlen(word);
	int x = width * idx / (no_word + 1);
	for(int y = 1; y < height; y++){

		LockDisplay();

		if(y > 1)
			Erase(x, y - 1, len);

		gotoxy(x, y);
		printf("%s", word);

		fflush(stdout);

		UnlockDisplay();

		usleep(100000);
	}
}

void Erase(int sx, int sy, int len)
{
	gotoxy(sx, sy);
	for(int i = 0; i < len; i++)
		putchar(' ');
}

/*
Comments to 이희준:
	-Line ##: 이 학우님의 코드는 오류가 없어 보입니다.
Comments to 김시찬:
	-Line ##: 코드가 원본 파일로 되어있습니다.
*/