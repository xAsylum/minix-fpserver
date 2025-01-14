#include <errno.h>
#include <lib.h>
#include <unistd.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

#include <assert.h>

#define OK 0

volatile int signal_flag;

void handler(int s){
    signal_flag=1;
}

int main(int argc, char * argv[]){
	int res;
	int val=0;
	pid_t ch1, ch2;

    struct sigaction sa;
    sa.sa_handler=handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags=0;
    sigaction(SIGUSR1, &sa, NULL);

    setsid();

	if ((ch1=fork())==0){
		//child
        while (!signal_flag) pause();
        printf("Child done.\n");
		return OK;
	}

	if ((ch2=fork())==0){
		//child
        res = wait_exit(ch1);
        if ((res!=-1) || (errno!=EINTR)){
            printf("FAILURE\n");
            kill(0, SIGINT);
        };
        printf("Waiting done.\n");
		return OK;
	}

	if ((ch1<0) || (ch2<0)) return 1;

	//parent
    sleep(1);

    kill(ch2, SIGUSR1);
    
    sleep(1);
    if (waitpid(ch2, NULL, WNOHANG)!=ch2) kill(0,SIGUSR2);

    kill(ch1, SIGUSR1);

	while (wait(NULL)>0);
	return OK;
}
