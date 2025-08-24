/*

	compilation:
		gcc hw5_3.c StringQueue.c Console.c -o hw5_3
	주성
	깔끔하게 잘 짜인 것 같다. 다만 큐 삽입의 성공여부와 상관없이 출력하고 있어 다소 느려질 수 있을 것 같다. 나와 달리 데드락 발생시 사용자에게 종료를 맡긴 점 또한 인상깊었다.

	태주
	pthread_create 실패시 perror를 사용하여 안전하게 종료하는 것은 인상깊었다.
	lockDisplay와 unlockDisplay를 잘 사용하여 레이스 컨디션이 일어나지 않게 제어한 것이 인상깊었다. Mysleep을 사용하여 정밀하게 제어한 것이 인상깊었다.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <unistd.h>
#include <pthread.h>

#include <semaphore.h>


#include "Console.h"
#include "StringQueue.h"


#define TRUE 1
#define FALSE 0

#define ESC 27

#define MAXQ 5

int screen_width = 0;
int screen_height = 0;

int cont = TRUE;

// TO DO: declare semaphores and a mutex
sem_t full;
sem_t empty;
pthread_mutex_t mut;
int prod_d;


void* Producer(void *vparam);
void* Consumer(void *vparam);

int main(int argc, char *argv[])
{
	if(argc < 3){
		printf("Usage: %s <prod_interval> <cons_interval>\n", argv[0]);
		exit(0);
	}

	screen_width = getWindowWidth();
	screen_height = getWindowHeight() - 3;

	clrscr();

	int prod_interval = atoi(argv[1]);
	if(prod_interval == 0)
		prod_interval = 1;

	int cons_interval = atoi(argv[2]);
	if(cons_interval == 0)
		cons_interval = 1;

	StringQueue q;
	Queue_Init(&q, prod_interval, cons_interval);

	// TO DO: initialize semaphores and mutex
	if(sem_init(&full, 0, 0) < 0){
		perror("Error : empty init failed.");
	}
	if(sem_init(&empty, 0, MAXQ) < 0){
		perror("Error : full init failed.");
		exit(1);
	}
	if(pthread_mutex_init(&mut, NULL) < 0){
		perror("Error : mutex init failed.");
		exit(1);
	}


	// TO DO: create producer thread
	pthread_t producer_tid = 0;
	pthread_create(&producer_tid, NULL, Producer, (void*)&q);


	sleep((BUFFER_SIZE + 1) / 2);

	// TO DO: create consumer thread
	pthread_t consumer_tid = 0;
	pthread_create(&consumer_tid, NULL, Consumer, (void*)&q);




	sleep(30);				// wait for 30 sec
	cont = FALSE;

	// TO DO: wait for the producer and the consumer
	pthread_join(consumer_tid, NULL);
	pthread_join(producer_tid, NULL);

	
	// TO DO: destroy semaphores and the mutex
	sem_destroy(&full);
	sem_destroy(&empty);
	pthread_mutex_destroy(&mut);


	gotoxy(1, screen_height);
	printf("Bye!\n");

	return 0;
}

void* Producer(void *vparam)
{
	const int no_mesg = 10;
	static char message[][256] = {
		"Even the darkest night will end and the sun will rise.",
		"You are stronger than you think, and braver than you feel.",
		"It’s okay to not be okay. Take your time.",
		"Every day is a new beginning. Take a deep breath and start again.",
		"This too shall pass.",
		"You’re not alone. I’m here for you.",
		"Believe in yourself—you’ve made it through before, and you will again.",
		"Your story isn’t over yet.",
		"One small step at a time is still progress.",
		"Keep going. Your future self will thank you."
	};

	StringQueue *q = (StringQueue *)vparam;

	while(cont){
		// TO DO: choose a random number idx in range [0, no_mesg)
		//		  message[idx] is the message to insert
		int idx = rand() % no_mesg;

		// TO DO: implement entry section
		sem_wait(&empty);
		pthread_mutex_lock(&mut);

		// TO DO: insert message[idx] into the queue and display the queue
		int result_i = Queue_Insert(q, message[idx]);

		// TO DO: implement exit section
		pthread_mutex_unlock(&mut);
		sem_post(&full);

		if(result_i == TRUE){
			Queue_Display(q, screen_width, screen_height);
		}


		// TO DO: wait for q->prod_interval seconds
		sleep(q->prod_interval);
	}
	prod_d = TRUE;

	return NULL;
}

void* Consumer(void *vparam)
{
	StringQueue *q = (StringQueue *)vparam;
	char buffer[128] = "";

	while(cont||!prod_d){
		// TO DO: implement entry section
		sem_wait(&full);
		pthread_mutex_lock(&mut);

		// TO DO: delete a message from the queue in buffer
		int result_d = Queue_Delete(q, buffer);

		// TO DO: implement exit section
		pthread_mutex_unlock(&mut);
		sem_post(&empty);

		// TO DO: if deletion was successful, display the output message at coordinate (1, 1)
		//		  then, display the queue
		if(result_d == TRUE){
			Queue_Display(q, screen_width, screen_height);
			gotoxy(1, 1);
			for(int i = 1; i <= screen_width; i++)
				putchar(' ');
			gotoxy(1, 1);
			printf("Message for you [%s]\n", buffer);
			fflush(stdout);
		}

		// TO DO: wait fir q->cons_interval seconds
		sleep(q->cons_interval);

	}

	return NULL;
}

