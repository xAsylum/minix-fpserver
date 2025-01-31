#include <sys/cdefs.h>
#include "namespace.h"
#include <minix/endpoint.h>
#include <minix/com.h>
#include <minix/rs.h>
#include <minix/ipc.h> 
#include <lib.h>
#include <unistd.h>
#include <stdlib.h>
#include <errno.h>
#include <stdio.h>
#include <fps.h>

endpoint_t _get_fps_endpoint();

int wait_exit(pid_t p) {
    endpoint_t fps = _get_fps_endpoint();
    if(fps == -1) {
        printf("invalid fps endpoint!\n");
        errno = ENOSYS;
        return -1;
    }
    message m;
    m.m_type = FPS_WATCH_USER;
    m.m1_i1 = p;
    int r;
    // printf("sending to fps\n");
    if((r = _syscall(fps, FPS_WATCH_USER, &m)) == 0) return 0;
    errno = -m.m_type;
    return -1;
}

endpoint_t _get_fps_endpoint() {
    message m;
    if(_syscall(PM_PROC_NR, PM_GET_FPS_ENDPOINT, &m) != 0) return -1;
    return m.m1_i1;
}
