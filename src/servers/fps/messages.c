#include "inc.h"	
#include <minix/endpoint.h>


int message_waiting_for(message* m_ptr) {
    // printf("[FPS] Message waiting for from %d\n", m_ptr->m1_i1);
    pid_t watcher = m_ptr->m1_i1;
    message mess;
    mess.m_type = PM_GET_ENDPOINT;
    mess.m1_i1 = watcher;
    int r;
    if ((r = sendrec(PM_PROC_NR, &mess)) != OK) { 
        // printf("Invalid PM response %d\n", r);
        return EINVAL;
    }
    endpoint_t watcher_endpt = mess.m1_i1;
    int res;
    m_ptr->m1_i1 = waiting_for(watcher_endpt, &res);
    if(res != 1) {
        // printf("Invalid waiting_for response %d\n", res);
        return EINVAL;
    }
    // printf("[FPS] Returning OK\n");
    return OK;
}

int message_watch(message* m_ptr, endpoint_t watcher) {
    int user_watch = 0;
    pid_t wpid = -1;
    endpoint_t watched =(endpoint_t)m_ptr->m1_i1;
    if(m_ptr->m_type == FPS_WATCH_USER) {
        user_watch = 1;
        wpid = m_ptr->m1_i1;
        message mess;
        mess.m_type = PM_GET_ENDPOINT;
        mess.m1_i1 = m_ptr->m1_i1;
        if (sendrec(PM_PROC_NR, &mess) != OK) { 
            // printf("PM couldn't process request for pid: %d, return message: %d\n", mess.m1_i1, mess.m_type);
            return ESRCH;
        }
        // printf("[FPS] Waiting for endpoint: %d\n", mess.m1_i1);
        if(mess.m1_i1 == NONE) {
            // printf("[FPS] Invalid endpoint\n");
            return ESRCH;
        }
        watched = (endpoint_t)mess.m1_i1;
    }
    // printf("[FPS] Adding watch, pid: %d, endpoint: %d, watcher: %d %d\n", m_ptr->m1_i1, watched, watcher, user_watch);
    add_watch(watched, watcher, user_watch, wpid);
    if(user_watch == 1)
        return EDONTREPLY; 
    return OK; //reply if system process;
}

int message_cancel_watch(message* m_ptr, endpoint_t watcher) {
    remove_watch((endpoint_t)m_ptr->m1_i1, watcher);
    return OK;
}


int message_interrupt(message* m_ptr) {
    //printf("[FPS]: Handling interrupt\n");
    handle_interrupt(m_ptr->m1_i1);
    return EDONTREPLY;
}

int message_finished(message* m_ptr) {
    handle_finished(m_ptr->m1_i1);
    return EDONTREPLY;
}

int message_query(message* m_ptr, endpoint_t watcher) {
    int unread;
    endpoint_t res = query_exit(watcher, &unread);
    m_ptr->m1_i1 = res;
    m_ptr->m1_i2 = unread;
    // printf("[FPS]: %d query: %d %d\n", watcher, res, unread);
    return OK;
}
