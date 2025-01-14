#include <lib.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

#include <assert.h>

#include "tst_lib.h"

#define TEST_DATA 7

int main(int argc, char * argv[]){
	int res;
	int val=0;
	pid_t ch;

	update_server_name(argc, argv);

	if ((ch=fork())==0){
		//child
		printf("Store to empty...\n");
		val = TEST_DATA;
		errno=0;
		res = store(val);
		printf("res: %d, errno: %d\n", res, errno);
		assert(	res == OK );
		return OK;
	}

	//parent
	if (ch<0) exit(1);
	while (wait(NULL)!=ch);

	printf("NBretrieve from empty...\n");
	res = retrieve_nb(&val);
	printf("res: %d, errno: %d\n", res, errno);
	assert(	res == -1 );

	return OK;
}
