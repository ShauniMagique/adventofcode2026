#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *longestpath(char *opath){
	int storage[6][2];
	char *pattern = "roygbv";
	for(int i = 0; i < 6; i++){
		storage[i][0] = pattern[i];
		storage[i][1] = 0;
	}
	int i = 0;
	while(opath[i]){
		for(int j = 0; j < 6; j++){
			if(opath[i] == storage[j][0]){
				storage[j][1]++;
				break;
			}
		}
		i++;
	}
	char *dst = malloc(sizeof(char) * (i + 1));
	if(!dst){
		free(opath);
		return NULL;
	}
	dst[i] = 0;
	int index = 0;
	i = 0;
	int j = 0;
	while(i < 6){
		while(storage[index][1] > 0){
			dst[j] = storage[index][0];
			j++;
			storage[index][1]--;
		}
		index--;
		if(index == -1)
			index = 5;
		i++;
	}
	free(opath);
	return dst;
}

int main(int argc, char **argv){
	// checking argc
	if(argc < 2){
		printf("Usage: %s <file>\n", argv[0]);
		return 1;
	}

	int mode = 0;
	if(strcmp(argv[2], "long") == 0)
		mode = 1;

	//opening file
	FILE *fp = fopen(argv[1], "r");
	if(!fp){
		printf("Can't open %s\n", argv[1]);
		return 2;
	}

	char c;
	char *path = NULL;
	char *tmppath;
	int i = 0;
	while((c = fgetc(fp)) != EOF){
		i++;
		tmppath = realloc(path, (i + 1) * sizeof(char));
		if(!tmppath){
			printf("Malloc error!\n");
			free(path);
			return 3;
		}
		path = tmppath;
		path[i - 1] = c;
		path[i] = 0;
	}
	fclose(fp);

	if(mode == 1){
		path = longestpath(path);
		if(!path){
			printf("Malloc error!\n");
			return 3;
		}
	}

	char *pattern = "roygbv";
	int dst = 0;
	i = 0;
	int j = 0;
	int lc = 'r';
	while(path[i]){
		if(path[i] == lc){
			j++;
			if(j == 6)
				j = 0;
			dst++;
		}
		while(pattern[j]){
			if(path[i] == pattern[j]){
				lc = path[i];
				break;
			}
			j++;
			dst++;
			if(j == 6)
				j = 0;
		}
		i++;
	}
	free(path);
	printf("Result is: %d\n", dst);
	return 0;
}