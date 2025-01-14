#include <lib.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

#include "tst_lib.h"



int main(int argc, char *argv[]){
	int res;
	int val;

	if (argc!=2) {
		printf("Syntax: %s num_to_store \n", argv[0]);
		exit(1);
	}

	val = atoi(argv[1]);

	res= store(val);
	printf("%s: res: %d, errno: %d\n", argv[0], res, errno);
	pause();
	return res;
}
