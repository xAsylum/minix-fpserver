#include <lib.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "tst_lib.h"


#define SIGNAL_MESSAGE "SIGNAL HANDLED\n"
void handler(){
    write(1, SIGNAL_MESSAGE, sizeof(SIGNAL_MESSAGE)-1);
}


int main(int argc, char *argv[]){
	int res;
	int val;

	if (argc!=2) {
		printf("Syntax: %s pid_to_wait_for \n", argv[0]);
		exit(1);
	}

    struct sigaction sa;

    sa.sa_handler = handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGUSR1, &sa, NULL);

	val = atoi(argv[1]);

	res= wait_exit(val);
	printf("%s: res: %d, errno: %d\n",argv[0], res, errno);
	return res;
}
