#include <stdio.h>
#include <stdlib.h>

#include <unistd.h>
#include <pthread.h>

#include "Console.h"


#define DEBUG	// comment-out this line after completion

#define TRUE 1
#define FALSE 0

#define ESC 27


#define FIGHTER_LEN 3
char fighter[] = "=B>";

typedef struct {
	int width, height;
	int key;
} FighterInfo;

int cont = TRUE;

void* MoveFighter(void *vparam);

void Erase(int x, int y, int len);
void DrawObject(int x, int y, char *object);


#define MISSLE_LEN 3
char missile[] = "-->";

typedef struct {
	int width;		// screen width
	int sx, sy;		// start coordinate
} MissileInfo;

void *Shoot(void *mparam);

int main()
{
	int screen_width = getWindowWidth();
	int screen_height = getWindowHeight() - 3;

	clrscr();
	gotoxy(1, screen_height + 1);
	printf("screen size = %d x %d. ", screen_width, screen_height);
	printf("press ESC to quit.");

#ifndef	DEBUG
	EnableCursor(FALSE);
#endif	//	DEBUG

	// create fighter thread
	FighterInfo fighterInfo = {screen_width, screen_height, 0 };
	pthread_t ftid = 0;

	pthread_create(&ftid, NULL, MoveFighter, &fighterInfo);

	while(fighterInfo.key != ESC){
		gotoxy(1, screen_height + 1);
		fighterInfo.key = getch();
	}

	cont = FALSE;

	gotoxy(1, screen_height);
	printf("Terminating fighter thread...");
	fflush(stdout);

	pthread_join(ftid, NULL);
	gotoxy(1, screen_height + 2);
	printf("Bye!\n");

#ifndef	DEBUG
	EnableCursor(TRUE);
#endif	//	DEBUG

	return 0;
}

void* MoveFighter(void *vparam)
{
	FighterInfo *param = (FighterInfo *)vparam;

	int x = param->width / 2;
	int y = param->height / 2;
	int dx = 0, dy = 0;

	int powerup = FALSE;
    
	// Comments of 이희준 : 시험 조건에 Deallocate param 이 있으므로 mparam을 동적 선언하고 free(param); 을 사용하면 좋을 것 같다.
	pthread_t tid[100];

    /* Previous Code
	MissileInfo mparam[100];
	*/
    // New Code
    MissileInfo *mparam = (MissileInfo*)malloc(sizeof(MissileInfo) * 100);

	int mcount = 0;

	while(cont){
		int prevx = x;
		int prevy = y;
		
		if(param->key != 0){
			switch(param->key){
			case 'i':
				dx = 0;
				dy = -1;
				break;

			case 'j':
				dx = -1;
				dy = 0;
				break;

			case 'k':
				dx = 0;
				dy = 1;
				break;

			case 'l':
				dx = 1;
				dy = 0;
				break;

			case 'p':
				powerup = 1 - powerup;
				break;

			case ' ':
				//Shoot(x + FIGHTER_LEN, y, param->width);
				mparam[mcount].sx = x + FIGHTER_LEN;
				mparam[mcount].sy = y;
				mparam[mcount].width = param->width;
				// Commments of 김시찬 : pthread_create 에러 처리를 하면 좋을 것 같다.
				/* Previous Code
				pthread_create(&tid[mcount], NULL, Shoot, &mparam[mcount]);
				*/
			    // New Code
				if(pthread_create(&tid[mcount], NULL, Shoot, &mparam[mcount]) != 0) {
					fprintf(stderr, "Pthread Create Error\n");
					free(mparam);
					return 0;
				}
                mcount++;
				if(mcount >= 90) mcount = 0;

				if(powerup){
					if(y > 1)
						//Shoot(x + FIGHTER_LEN, y-1, param->width);
                        mparam[mcount].sx = x + FIGHTER_LEN;
				        mparam[mcount].sy = y - 1;
				        mparam[mcount].width = param->width;
						/* Previous Code
				        pthread_create(&tid[mcount], NULL, Shoot, &mparam[mcount]);
						*/
				    	// New Code
						if(pthread_create(&tid[mcount], NULL, Shoot, &mparam[mcount]) != 0) {
							fprintf(stderr, "Pthread Create Error\n");
							free(mparam);
							return 0;
						}
                        mcount++;
				        if(mcount >= 90) mcount = 0;
					if(y < param->height)
						//Shoot(x + FIGHTER_LEN, y+1, param->width);
                        mparam[mcount].sx = x + FIGHTER_LEN;
				        mparam[mcount].sy = y + 1;
				        mparam[mcount].width = param->width;
						/* Previous Code
				        pthread_create(&tid[mcount], NULL, Shoot, &mparam[mcount]);
						*/
						// New Code
						if(pthread_create(&tid[mcount], NULL, Shoot, &mparam[mcount]) != 0) {
							fprintf(stderr, "Pthread Create Error\n");
							free(mparam);
							return 0;
						}
						mcount++;
			        	if(mcount >= 90) mcount = 0;
				}
				break;

			default:
				dx = dy = 0;
				break;
			}

			param->key = 0;
		}

		if(x + dx < 1 || x + dx + FIGHTER_LEN - 1 > param->width)
			dx = 0;
		if(y + dy < 1 || y + dy > param->height)
			dy = 0;

		x += dx;
		y += dy;

		Erase(prevx, prevy, FIGHTER_LEN);
		DrawObject(x, y, fighter);
		fflush(stdout);

        // New Code
		free(mparam);

		usleep(50000);
	}
}

void Erase(int x, int y, int len)
{
	LockDisplay();

	gotoxy(x, y);
	for(int i = 0; i < len; i++)
		putchar(' ');

	UnlockDisplay();
}

void DrawObject(int x, int y, char *object)
{
	LockDisplay();

	gotoxy(x, y);
	printf("%s", object);

	UnlockDisplay();
}

void *Shoot(void *mparam)
{
	// implement this function
    MissileInfo *param = (MissileInfo*) mparam;

	while(cont != FALSE) {
	    int prevx = param->sx;
		Erase(prevx, param->sy, 3);
		param->sx += 1;
		if(param->sx >= param->width) break;
	    DrawObject(param->sx, param->sy, missile);
		fflush(stdout);
		usleep(10000);
	}
}

/*
Comments to 이희준:
	-Line 205-210: pthread_create에 에러 처리를 하면 좋을 것 같다.
Comments to 김시찬:
	-Line ##: pthread_detach(tid)를 쓸 필요가 없어 보입니다.
*/