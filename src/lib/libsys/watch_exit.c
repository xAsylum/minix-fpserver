#include <sys/cdefs.h>
#include <minix/endpoint.h>
#include <minix/com.h>
#include <minix/ipc.h> 
#include <lib.h>
#include <unistd.h>
#include <stdlib.h>
#include <errno.h>
#include <stdio.h>
#include <fps.h>

endpoint_t _get_fps_endpoint();

int watch_exit(endpoint_t p) {
    endpoint_t fps = _get_fps_endpoint();
    if(fps == -1) return -1;
    message m;
    m.m1_i1 = p;
    return _syscall(fps, FPS_WATCH_SYSTEM, &m);
    return 0;
}

int cancel_watch_exit(endpoint_t p) {
    endpoint_t fps = _get_fps_endpoint();
    if(fps == -1) return -1;
    message m;
    m.m1_i1 = p;
    return _syscall(fps, FPS_CANCEL, &m);
}

int query_exit(endpoint_t* res) {
    endpoint_t fps = _get_fps_endpoint();
    if(fps == -1) return -1;
    message m;
    if(_syscall(fps, FPS_QUERY, &m) != 0) return -1;
    *res = m.m1_i1;
    //printf("[LIBSYS]: query: %d %d\n", *res, m.m1_i2);
    return m.m1_i2;
}

endpoint_t _get_fps_endpoint() {
    message m;
    if(_syscall(PM_PROC_NR, PM_GET_FPS_ENDPOINT, &m) != 0) return -1;
    return m.m1_i1;
}