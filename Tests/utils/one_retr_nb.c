#include <lib.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

#include "tst_lib.h"



int main(int argc, char *argv[]){
	int res;
	int val;

	if (argc!=1) {
		printf("No args expected!\n");
		exit(1);
	}

	res= retrieve_nb(&val);
	printf("%s: val: %d, res: %d, errno: %d\n", argv[0], val, res, errno);
	return res;
}
