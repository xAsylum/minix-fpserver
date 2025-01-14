#include <errno.h>
#include <lib.h>
#include <unistd.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

#include <assert.h>

#define OK 0

#define ROUNDS 5
#define WAITERS 7

volatile int signal_flag;

void handler(int s){
    signal_flag=1;
}

int main(int argc, char * argv[]){
	int res;
	int val=0;
	pid_t ch1, ch2;
    pid_t ch[ROUNDS];

    setsid();

    struct sigaction sa;
    sa.sa_handler=handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags=0;
    sigaction(SIGUSR1, &sa, NULL);


    for (int r=0; r<ROUNDS; r++){
        if ((ch1=fork())==0){
            //child
            while (!signal_flag) pause();
            printf("Child %d done.\n", r);
    		return OK;
        }
        assert(ch1>0);
        ch[r]=ch1;

        for (int w=0; w<WAITERS; w++){
            if ((ch2=fork())==0){
                int res=wait_exit(ch1);
                if (res!=0) kill(0, SIGINT); //kill all
                write(1,".",1);
                return OK; 
            }
            assert(ch2>0);
        }
    }

    for (int r=ROUNDS-1; r>=0; r--){
        sleep(1);
        write(1,"\n",1);
        kill(ch[r], SIGUSR1);
    }
    
    sleep(1);
    signal(SIGINT, SIG_IGN);
    kill(0, SIGINT);

	return OK;
}
