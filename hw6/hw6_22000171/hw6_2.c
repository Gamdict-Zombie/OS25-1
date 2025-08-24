#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TRUE 1
#define FALSE 0
#define MAX_BUFF 255

int m = 0;
int n = 0;
int* ptbr = NULL;
int ptlr = 0;
int mask = 0;

int ReadTable(const char *filename, int verbose);
void FreeTable();
int l2p(int la, int verbose);
int isNum(char *chararr);
void trimNewLine(char *chararr);

int main(int argc,char *argv[]){
	if(argc <= 1){
		printf("Usage: %s <page_table>\n", argv[0]);
		return 0;
	}
	int ret = ReadTable(argv[1], TRUE);
	if(ret == FALSE)
		exit(1);
	int step = 1;
	int max_la = ptlr * (1 << n);
	if(max_la > 20)
		step = max_la / 20;

	printf("max_la = 0x%x (%d)\n", max_la, max_la);

	for(int la = 0; la <= max_la; la += step){
#ifdef _DEBUG
int pa = l2p(la, TRUE);
#else
		int pa = l2p(la, FALSE);
		printf("\t0x%x (%d)--> 0x%x (%d)\n", la, la, pa, pa);
#endif
	}

	FreeTable();
	printf("Bye!\n");
	return 0;
}

int ReadTable(const char *filename, int verbose){
	#ifdef _DEBUG
	printf("Read Start\n");
	#endif
	FILE *fp;
	fp = fopen(filename, "r");
	if(fp == NULL){
		printf("[Error] ReadTable : File open failed.\n");
		return FALSE;
	}
#ifdef _DEBUG
printf("file open\n");
#endif
	char tempLine[MAX_BUFF] = {0};

	int index = 0;
	do{
		strcpy(tempLine, "");
		fgets(tempLine, sizeof(tempLine), fp);
		trimNewLine(tempLine);
		int isnum = isNum(tempLine);
		if(!isnum){
			printf("[Error] ReadTable : Invalid format. Please check the file. (%s)\n", tempLine);
			fclose(fp);
			return FALSE;
		}
		switch(index){
			case 0:
				m = atoi(tempLine);
				break;
			case 1:
				n = atoi(tempLine);
				break;
			case 2:
				ptlr = atoi(tempLine);
				break;
			default:
				break;
				
		}
		index++;
	}while(strlen(tempLine) != 0);
	if(index != 4){
		printf("[Error] ReadTable : Invalid header format.\n");
		return FALSE;
	}
#ifdef _DEBUG
printf("End head\n");
#endif

	if(n > m){
		printf("[Error] ReadTable : Page offset must be small then size of local address space.\n");
		return FALSE;
	}
	int size = 1 << (m-n);
	ptbr = (int*)malloc(sizeof(int) * size);

	index = 0;
	while(!feof(fp) && index < ptlr){
		strcpy(tempLine, "");
		fgets(tempLine, sizeof(tempLine), fp);
		trimNewLine(tempLine);
		int isnum = isNum(tempLine);
		if(!isnum){
			printf("[Error] ReadTable : Invalid page table entrie (%s).\n",tempLine);
			fclose(fp);
			return FALSE;
		}
		ptbr[index] = atoi(tempLine);
		index++;
	}
	mask = (1 << n) - 1;
	if(verbose){
		printf("page table\n");
		printf("\tm = %d, n = %d\n", m, n);
		printf("\tpage size = %d\n", (1 << n));
		printf("\tmaximum number of pages = %d\n", size);
		printf("\tptlr = %d\n", ptlr);
		printf("\toffset mask = 0x%x\n",mask);
		for(int i = 0; i < ptlr; i++){
			printf("\tptbr[%d] = %d\n", i, ptbr[i]);
		}
	}
	fclose(fp);
	return TRUE;
}

void FreeTable(){
	free(ptbr);
	ptbr = NULL;
	m = n = ptlr = mask = 0;
}

int l2p(int la, int verbose){
	int pn = la >> n;
	if(pn >= ptlr) return -1;
	int fn = ptbr[pn];
	int offset = (la & mask);
	int pa = ((fn << n) | offset);
	if(verbose){
		printf("Logical to Physical\n");
		printf("\tlogical address = 0x%x\n", la);
		printf("\tpage number = %d\n", pn);
		printf("\tframe number = %d\n", fn);
		printf("\toffset = %d\n", offset);
		printf("\tframe_number << %d = 0x%x\n", n, fn << n);
		printf("\tPhysical address = 0x%x\n", pa);
	}
	return pa;
}

int isNum(char *chararr){
	int size = strlen(chararr);
	for(int i = 0; i < size; i++){
		if(!isdigit(chararr[i])) return FALSE;
	}
	return TRUE;
}

void trimNewLine(char *chararr){
	int len = strlen(chararr);
	for(int i = 0; i < len; i++){
		if(chararr[i] == '\n' || chararr[i] == '\r')
			chararr[i] = '\0';
	}
}
