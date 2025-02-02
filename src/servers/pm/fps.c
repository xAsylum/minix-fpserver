#include "pm.h"
#include <signal.h>
#include <sys/time.h>
#include <string.h>
#include <minix/com.h>
#include "mproc.h"
#include "param.h"

int do_fps_init() {
	// printf("do_fps_init: %d\n", who_e);
	int proc_n;
	if (pm_isokendpt(who_e, &proc_n) != OK) {
		return SUSPEND;
  	}
	fps_endpoint = who_e;
	return OK;
}

int do_get_endpoint() {
	int proc_nr = who_p;
	pid_t req = (pid_t)m_in.m1_i1;
	// printf("do_get_endpoint: %d\n", req);
	int proc_n;
	if (pm_isokendpt(fps_endpoint, &proc_n) != OK) {
		return (SUSPEND);
  	}

	register struct mproc *process;
	endpoint_t endp;
	process = find_proc(req);
  	register struct mproc *rmp = &mproc[proc_nr];
	if(process == NULL) {
		// printf("[PM] Endpoint not found!");
		rmp->mp_reply.reply_res2 = NONE;
		return (OK);
	}
	endp = process->mp_endpoint;
	rmp->mp_reply.reply_res2 = endp;
	// printf("[PM] Endpoint found: %d!", endp);
	return (OK);
}

int do_get_fps_endpoint() {
	// printf("do_get_fps_endpoint: %d\n", who_e);
	int proc_nr = who_p;
    register struct mproc *rmp = &mproc[proc_nr];
    rmp->mp_reply.reply_res2 = fps_endpoint;
    return OK;
}