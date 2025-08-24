#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>
#include <ctype.h>
#include <unistd.h>

#define MAXBUFF  1024

int ls(char* dir, int recur, int level){
	DIR* dir_ptr = opendir(dir);
	struct dirent *entry = NULL;
	char path[MAXBUFF] = "";
	struct stat file_st = {0};
	if(dir_ptr == NULL){
		return -1;
	}
	printf("cur_dir = %s\n",dir);
	while((entry = readdir(dir_ptr)) != NULL){
		snprintf(path, MAXBUFF, "%s/%s", dir,entry->d_name);		
		if(stat(path, &file_st) != 0) memset(&file_st, 0, sizeof(file_st));
		for(int i = 0; i < level * 4; i++) printf(" ");
		printf("%-32s %04x %5d %ld\n", entry->d_name,entry->d_type, file_st.st_uid, file_st.st_size);
		if(recur == 1 && entry->d_type == DT_DIR && strcmp(entry->d_name,".") != 0 && strcmp(entry->d_name, "..") != 0)
			ls(path, recur, level+1);
	}
	closedir(dir_ptr);
	return 0;
}

int main(int argc, char *argv[]){
	printf(	"Welcome to my_shell0. This shell supports cd, ls, recur_ls, md, rd, exit commands.\n"
			" - cd <dir>: change directory\n"
			" - ls [<dir>]: list the files and subdurectories of the specified directory\n"
			"               if <dir> is omitted, list the current directory\n"
			" - recur_ls [<dir>]: list the files and subdirectories of the specified directory in a recursive way\n"
			"                     if <dir> is omitted, list the current directory\n"
			" - md <dir>: make a new directory\n"
			" - rd <dir>: remoe a directory\n"
			" - exit: print \"Bye!\" and terminate\n");
	char input[MAXBUFF] = "";
	char *cmd = NULL;
	char *directory = NULL;
	do{
		strcpy(input, "");
		printf("my_shell0 $ ");
		fgets(input,MAXBUFF-1,stdin);
		input[strcspn(input, "\n")] = '\0';
		if((cmd = strtok(input, " ")) == NULL)
			continue;
		for(int i = 0; i < strlen(cmd); i++)
			cmd[i] = tolower(cmd[i]);

		printf("input command = \"%s\"\n", cmd);
		if((directory = strtok(NULL," ")) == NULL){
			directory = ".";
			printf("cmd = ([%s], [NULL])\n\n", cmd);
		}
		else
			printf("cmd = ([%s], [%s])\n\n", cmd, directory);

		if(strcmp(cmd, "cd") == 0){
			if(chdir(directory) != 0)
				printf("Fail to change directory. Please check directory.\n");
		}
		else if(strcmp(cmd, "ls") == 0){
			if(ls(directory,0,0) != 0)
				printf("Fail to ls.\n");
		}
		else if(strcmp(cmd,"recur_ls") == 0){
			if(ls(directory,1,0) != 0)
				printf("Fail to recur_ls.\n");
		}
		else if(strcmp(cmd,"md") == 0){
			if(mkdir(directory, 0755) != 0)
				printf("Fail to make a new directory.\n");
		}
		else if(strcmp(cmd,"rd") == 0){
			if(rmdir(directory) != 0)
				printf("Fail to remove the directory.\n");
		}
		else if(strcmp(cmd,"exit") == 0){
			printf("Bye!\n");
			break;
		}
		else{
			printf("Invalid command, This shell supports cd, ls, recur_ls, md, ed, exit\n");
		}
	}while(cmd == NULL || strcmp(cmd, "exit") != 0);

	return 0;
}
