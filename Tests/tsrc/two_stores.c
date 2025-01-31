#include <lib.h>
#include <unistd.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

#include <assert.h>

#include "tst_lib.h"

#define TEST_DATA 7


int main(int argc, char * argv[]){
	int res;
	int val=0;
	pid_t ch1, ch2;

	update_server_name(argc, argv);
	
	printf("Store to empty...\n");
	errno=0;
	res = store(TEST_DATA);
	printf("res: %d, errno: %d\n", res, errno);
	assert(	res == OK );
	

	if ((ch1=fork())==0){
		//child
		res = store(TEST_DATA + 1); // blocks here and gets killed by signal
		printf("FAIL\n");
		return 1;
	}

	if ((ch2=fork())==0){
		//child
		res = store(TEST_DATA + 2); // blocks here
		assert(res == OK);
		pause();
		return OK;
	}

	if ((ch1<0) || (ch2<0)) return 1;

	//parent
    sleep(1);
	if (kill(ch1, SIGTERM) != 0) printf("KILL failed.\n");
	while (wait(NULL)!=ch1);
	sleep(1);	

	res = retrieve_nb(&val);
	printf("res: %d, val: %d\n", res, val);
	assert(res == OK);
	assert(val = TEST_DATA);


	res = retrieve_nb(&val);
	printf("res: %d, val: %d\n", res, val);
	assert(res == OK);
	assert(val == TEST_DATA+2 );

	return OK;
}
