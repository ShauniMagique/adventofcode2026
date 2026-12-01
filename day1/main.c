#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int ati(char *s){
	int dst = 0;
	int i = 0;
	while(isdigit(s[i]))
		dst = (dst * 10) + (s[i++] - 48);
	return dst;
}

int chkapp(int n, int **table, int index){
	int i = 0;
	while(i < index){
		if(n == table[i++][0])
			return 1;
	}
	return 0;
}

void appincr(int n, int **table, int index){
	int i = 0;
	while(i < index){
		if(n == table[i][0]){
			table[i][1]++;
			return;
		}
		i++;
	}
}

void freeall(int **table, int index){
	while(index >= 0)
		free(table[index--]);
	free(table);
}

int mallocerror(int **table, int index){
	if(table)
		freeall(table, index - 1);
	printf("Malloc error!\n");
	return 3;
}

unsigned long resultator(int **table, int index, int mode){
	int a = 0, b = 0, c = 0;
	int i = 0;

	while(i < index){
		if(mode == 1){
			if(table[a][1] > table[i][1])
				a = i;
		}
		else{
			if(table[a][1] < table[i][1])
				a = i;
		}
		i++;
	}	
	i = 0;
	while(i < index){
		if(i == a && i < index){
			i++;
			continue;
		}
		if(mode == 1){
			if(table[b][1] > table[i][1])
				b = i;
		}
		else{
			if(table[b][1] < table[i][1])
				b = i;
		}
		i++;
	}	
	i = 0;
	while(i < index){
		if((i == a || i == b) && i < index){
			i++;
			continue;
		}
		if(mode == 1){
			if(table[c][1] > table[i][1])
				c = i;
		}
		else{
			if(table[c][1] < table[i][1])
				c = i;
		}
		i++;
	}

	a = table[a][0];
	b = table[b][0];
	c = table[c][0];	
	return a * b * c;
}

int main(int argc, char **argv){
	// check for number of args
	if(argc != 3){
		printf("Usage: %s <file> <mode>\n", argv[0]);
		return 1;
	}

	int mode = 0;
	if(strcmp(argv[2], "bottom") == 0)
		mode = 1;
	
	// open file
	FILE *fp = fopen(argv[1], "r");
	char buf[5];
	if(!fp){
		printf("Can't open %s\n", argv[1]);
		return 2;
	}

	// check for file length and creating table
	int newdigits = 1;
	int **table = NULL;
	int **tmptable;
	int tmp;
	while(fgets(buf, sizeof(buf), fp)){
		tmp = ati(buf);
		if(!table){
			table = malloc(sizeof(int *));
			if(!table)
				return mallocerror(table, 0);
			table[0] = malloc(sizeof(int) * 2);
			if(!table[0])
				return mallocerror(table, newdigits);
			table[0][0] = tmp;
			table[0][1] = 1;
		}
		else if(!chkapp(tmp, table, newdigits)){
			newdigits++;
			tmptable = realloc(table, newdigits * sizeof(int *));
			if(!tmptable)
				return mallocerror(table, newdigits - 1);
			table = tmptable;
			table[newdigits - 1] = malloc(sizeof(int) * 2);
			if(!table[newdigits - 1])
				return mallocerror(table, newdigits);
			table[newdigits - 1][0] = tmp;
			table[newdigits - 1][1] = 1;
		}
		else
			appincr(tmp, table, newdigits);
	}
	fclose(fp);

	// parse what is the three biggers numbers
	unsigned long result = resultator(table, newdigits, mode);
	printf("Result is: %lu\n", result);
	freeall(table, newdigits - 1);
	return 0;
}