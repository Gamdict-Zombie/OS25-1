#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>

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
	if(argc == 1)
		ls(".",1,0);
	else
		ls(argv[1],1,0);
	return 0;
}
