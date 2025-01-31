#include <lib.h>
#include <unistd.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

#include <assert.h>

#include "tst_lib.h"

#define TEST_DATA 7
#define N 54


int main(int argc, char * argv[]){
	int res;
	int val=0;
	int i;

	update_server_name(argc, argv);

 	setsid();

	errno=0;
	res = store_nb(TEST_DATA);
	printf("res: %d, errno: %d\n", res, errno);
	assert(	res == OK );
	
	for (i=0; i < N; i++){
		if (fork()==0){
			//child
			res = store(TEST_DATA + i); // blocks here and gets killed by signal
			fprintf(stderr, "FAIL\n");
			return 1;
		}
	}
	
	signal(SIGINT, SIG_IGN);
	
	if (fork()==0){
		//child
		res = store(TEST_DATA-1); // blocks here
		assert(res == OK);
		sleep(1);
		return OK;
	}

	//parent
	if (kill(0, SIGINT) != 0) {
		printf("KILL failed.\n");
		return 1;
	}
	i=0;
	while (i < N){
		if (wait(NULL) > 0) i++;
		else return 1;
	}

	res = retrieve_nb(&val);
	printf("res: %d, val: %d\n", res, val);
	assert(res == OK);
	assert(val = TEST_DATA);

	res = retrieve_nb(&val);
	printf("res: %d, val: %d\n", res, val);
	assert(res == OK);
	assert(val == TEST_DATA-1 );

	res = retrieve_nb(&val);
	printf("res: %d, errno: %d\n", res, errno);
	assert(res == -1);
	assert(errno == ENODATA);

	return OK;
}
