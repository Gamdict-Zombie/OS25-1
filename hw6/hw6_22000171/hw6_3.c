#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TRUE 1
#define FALSE 0
#define MAX_BUFF 255


typedef struct {
	int limit, base;
} Descriptor;

Descriptor *stbr = NULL;
int stlr = 0;

int ReadTable(const char *filename, int verbose);
void FreeTable();
int l2p(int sn, int offset, int verbose);
int isNum(char *chararr);
void trimNewLine(char *chararr);

int main(int argc,char *argv[]){
	if(argc == 1){
		printf("Usage: %s <page_table>\n", argv[0]);
		return 0;
	}

	int ret = ReadTable(argv[1], TRUE);
	if(ret == FALSE)
		exit(1);

	for(int sn = 0; sn < stlr; sn++){
		Descriptor *d = &stbr[sn];
		int offset[] = {0, d->limit/2, d->limit - 1, d->limit};

		for(int j = 0; j < 4; j++)
			#ifdef _DEBUG
				l2p(sn, offset[j], TRUE);
			#else
			printf("\t(%d, %d) -> %d\n", sn, offset[j], l2p(sn, offset[j], FALSE));
			#endif

		putchar('\n');
	}
	
	printf("\t(%d, %d) -> %d\n", stlr, 0, l2p(stlr, 0, FALSE));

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

	fgets(tempLine, sizeof(tempLine), fp);
	trimNewLine(tempLine);
	if(!isNum(tempLine)){
		printf("[Error] ReadTable : Invalid format. Please check the file. (%s)\n", tempLine);
		fclose(fp);
		return FALSE;
	}
	stlr = atoi(tempLine);
	
	fgets(tempLine, sizeof(tempLine), fp);
	trimNewLine(tempLine);
	if(strlen(tempLine) != 0){
		printf("[Error] ReadTable : Invalid header format.\n");
		fclose(fp);
		return FALSE;
	}
#ifdef _DEBUG
printf("End head\n");
#endif

	stbr = (Descriptor*)malloc(sizeof(Descriptor) * stlr);

	int index = 0;
	do{
		fgets(tempLine, sizeof(tempLine), fp);
		trimNewLine(tempLine);
		if(!isNum(tempLine)){
			printf("[Error] ReadTable : Invalid limit of segment. (%s)\n",tempLine);
			fclose(fp);
			return FALSE;
		}
		if(index >= stlr) break;
		stbr[index].limit = atoi(tempLine);
		index++;
	}while(strlen(tempLine));
	if(index != stlr){
		printf("[Error] ReadTable : Please check num of limit.\n");
		return FALSE;
	}

	index = 0;
	while(!feof(fp) && index < stlr){
		fgets(tempLine, sizeof(tempLine), fp);
		trimNewLine(tempLine);
		int isnum = isNum(tempLine);
		if(!isnum){
			printf("[Error] ReadTable : Invalid page table entry. (%s).\n",tempLine);
			fclose(fp);
			return FALSE;
		}
		stbr[index].base = atoi(tempLine);
		index++;
	}
	if(index != stlr){
		printf("{Error] ReadTable : Please check num of base.\n");
		return FALSE;
	}

	if(verbose){
		printf("Segment Table\n");
		printf("\tstlr = %d\n", stlr);
		for(int i = 0; i < stlr; i++){
			printf("\tlimit = %d,\tbase = %d\n", stbr[i].limit, stbr[i].base);
		}
	}
	fclose(fp);
	return TRUE;
}

void FreeTable(){
	free(stbr);
	stbr = NULL;
	stlr = 0;
}

int l2p(int sn, int offset, int verbose){
	if(sn > stlr-1){
		return -1;
	}
	int pa = stbr[sn].base + offset;
	if(offset >= stbr[sn].limit) pa = -1;

	if(verbose){
		printf("Logical to Physical\n");
		printf("\tSegment number = %d\n", sn);
		printf("\tlimit = %d, base = %d\n", stbr[sn].limit, stbr[sn].base);
		printf("\tlogical address (%d, %d) -> %d\n",sn ,offset, pa);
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
