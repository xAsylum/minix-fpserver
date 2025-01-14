#define _NETBSD_SOURCE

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
	int i,j,c;

	update_server_name(argc, argv);

	setsid();

	errno=0;
	res = store_nb(TEST_DATA);
	printf("res: %d, errno: %d\n", res, errno);
	assert(	res == OK );
	
	c = 0;
	for (i=0; i < N; i++){
		j= random();
		c+= (j&1);
		if (fork()==0){
			//child
			if (j & 1){
				signal(SIGINT, SIG_IGN);
				res = store(TEST_DATA + i+1);
				if (res!=OK){
					fprintf(stderr, "FAIL\n");
					return 1;
				}
                pause();
				return 0;	
			} else {
				res = store(TEST_DATA + i+1); // blocks here and gets killed by signal
				fprintf(stderr, "FAIL\n");
				return 1;
			}
		}
	}
	//parent
    printf("storers with ignored SIGINT: %d\n", c);
    sleep(1);
	signal(SIGINT, SIG_IGN);
	if (kill(0, SIGINT) != 0) {
		printf("KILL failed.\n");
		return 1;
	}
	i=0;
	while (i < N-c){
		if (wait(NULL) > 0) i++;
		else return 1;
	}

	for (i=0; i< c+1; i++){
		res = retrieve_nb(&val);
		printf("%d: res: %d, val: %d errno: %d\n",i,  res, val, errno);
		assert(res == OK);
	}

	res = retrieve_nb(&val);
	printf("res: %d, errno: %d\n", res, errno);
	assert(res == -1);
	assert(errno == ENODATA);
    signal(SIGTERM, SIG_IGN);
    kill(0,SIGTERM);
	return 0;
}
