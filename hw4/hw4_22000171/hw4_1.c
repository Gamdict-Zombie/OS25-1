/***

	This is a multi-threaded program that prints prime numbers.
	A prime number is a natural number greater than 1 that has no positive divisors other than 1 and itself.
	
	The parent spawns the designated number of child threads, each of which tests a subset of numbers up to the upper bound and prints those that are prime.
	Once the time limit is reached, a time keeper thread terminates all child threads.

	Complete the code, by following the instructions.

	Hint) Do not specify an even number for the number of threads.
	Hint) Do not care the order in which prime numbers are printed.

	DO NOT MAKE UNNECESSARY CHANGES TO OTHER PARTS.

	Example) ./a.out 3 10							// no time limit
		no_thread = 3, upper = 10, time_limit = 0 sec
		Thread started (cur_idx = 0, no_thread = 3, upper = 10)		// Thread0 tests 0, 3, 6, 9
		[Thread  0] 3 is prime.
		Thread started (cur_idx = 1, no_thread = 3, upper = 10)		// Thread1 tests 1, 4, 7, 10
		[Thread  1] 7 is prime.
		[TimeKeeper] time_limit = 0
		Thread started (cur_idx = 2, no_thread = 3, upper = 10)		// Thread2 tests 2, 5, 8
		[Thread  2] 2 is prime.
		[Thread  2] 5 is prime.
		Bye!
		
	Example) ./a.out 15 100000000 2					// terminates in 2 second
		no_thread = 15, upper = 100000000, time_limit = 2 sec
		Thread started (cur_idx = 0, no_thread = 15, upper = 100000000)
		Thread started (cur_idx = 1, no_thread = 15, upper = 100000000)
		[Thread  1] 31 is prime.
		[Thread  1] 61 is prime.
		[Thread  1] 151 is prime.
		[Thread  1] 181 is prime.
		......
		[Thread  1] 811 is prime.
		Thread started (cur_idx = 2, no_thread = 15, upper = 100000000)
		[Thread  2] 2 is prime.
		[Thread  2] 17 is prime.
		[Thread  2] 47 is prime.
		[Thread  2] 107 is prime.
		......
		[Thread  1] 534811 is prime.
		[Thread 13] 530203 is prime.
		Time is over. Terminating threads...		// after about 2 seconds
		[Thread  7] 531457 is prime.
		[Thread 11] 526571 is prime.
		[Thread  8] 530093 is prime.
		[Thread  2] 535037 is prime.
		[Thread  4] 531229 is prime.
		[Thread 13] 530293 is prime.
		[Thread 14] 529709 is prime.
		[Thread  1] 534841 is prime.
		Bye!

***/
/*
	Park_Tea_Ju:
		we are same
	Hwang_Joo_Sung:
		perfect
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <unistd.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0

#define MAX_THREAD 16

typedef struct {
	int cur_idx;			// the index of current thread
	int no_thread;			// the total number of threads
	int upper;				// upper bound
} ThreadParam;

void* ThreadFn(void *vparam);
void* TimeKeeper(void *vparam);

int cont = TRUE;			// global variable to terminate threads after time limit

int main(int argc, char *argv[])
{
	if(argc < 3){
		printf("Usage: %s <no_thread> <upper> [<time_limit>]\n", argv[0]);
		exit(0);
	}

	int no_thread = atoi(argv[1]);
	if(no_thread > MAX_THREAD)
		no_thread = MAX_THREAD;

	int upper = atoi(argv[2]);
	int time_limit = (argc >= 4 ? atoi(argv[3]) : 0);

	printf("no_thread = %d, upper = %d, time_limit = %d sec\n", no_thread, upper, time_limit);

	pthread_t tid[MAX_THREAD] = { 0 };
	ThreadParam param[MAX_THREAD] = { 0 }; 

	for(int t = 0; t < no_thread; t++){
		param[t].cur_idx = t;
		param[t].no_thread = no_thread;
		param[t].upper = upper;

		// TO DO: create a thread using param[t]
		if(pthread_create(&tid[t], NULL, ThreadFn, (void *)&param[t]) != 0)
			perror("Error: ");

	}

	// TO DO: create a time-keeper thread using TimeKeeper() and time_limit
	pthread_t time_tid = 0;
	if(pthread_create(&time_tid, NULL, TimeKeeper, (void *)&time_limit) != 0){
		perror("Error: ");
		exit(-1);
	}

	// TO DO: wait for all threads, including the time-keeper
	for(int t = 0; t < no_thread; t++){
		pthread_join(tid[t], NULL);
	}
	pthread_join(time_tid, NULL);


	printf("Bye!\n");				// this message MUST be printed

	return 0;
}

void* ThreadFn(void *vparam)
// DO NOT MODIFY THIS FUNCTION
{
	ThreadParam *param = (ThreadParam *)vparam;

	printf("Thread started (cur_idx = %d, no_thread = %d, upper = %d)\n", param->cur_idx, param->no_thread, param->upper);

	for(int i = param->cur_idx; cont && i <= param->upper; i += param->no_thread){
		if(i < 2 || (i > 2 && i % 2 == 0))
			continue;

		int j = 0;
		for(j = 2; j <= i / 2; j++){
			if(i % j == 0)
				break;
		}

		if(j > i / 2){
			printf("[Thread %2d] %d is prime.\n", param->cur_idx, i);
			fflush(stdout);
		}
	}

	return NULL;
}

void* TimeKeeper(void *vparam)
{
	int time_limit = *(int*)vparam;

	printf("[TimeKeeper] time_limit = %d\n", time_limit);
	fflush(stdout);

	if(time_limit > 0){
		// TO DO: wait for time_limit seconds
		sleep(time_limit);

		// TO DO: set cont to FALSE
		cont = FALSE;

		// TO DO: display "Time is over. Teriminating threads...\n"
		printf("Time is over. Teriminating threads...\n");
		
		fflush(stdout);			// flush standard output
	}

	return NULL;
}
