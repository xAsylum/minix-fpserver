#include "inc.h"
#include <minix/endpoint.h>
#include <minix/config.h>

endpoint_t registered_endpoints[NR_PROCS];
int registered_endpoints_count = 0;

typedef struct {
    int watchers_count;
    endpoint_t watchers[NR_PROCS];
    endpoint_t watched_endpoint;
    pid_t watched_pid;
    int unread_notifications;
    int finished_notifications[NR_PROCS];
} client_instance;
client_instance clients[NR_PROCS];

int id_from_endpoint(endpoint_t endpoint) {
    for (int i = 0; i < registered_endpoints_count; i++) {
        if(registered_endpoints[i] == endpoint) return i;
    }
    return -1;
}

int register_endpoint(endpoint_t endpoint) {
    //printf("[FPS] Registering endpoint %d\n", endpoint);
    for (int i = 0; i < registered_endpoints_count; i++) {
        if(registered_endpoints[i] == endpoint){
            //printf("[FPS] Endpoint already in use: %d\n", endpoint);
            return i;
        }
    }
    registered_endpoints[registered_endpoints_count] = endpoint;
    clients[registered_endpoints_count].watchers_count = 0;
    clients[registered_endpoints_count].unread_notifications = 0;
    clients[registered_endpoints_count].watched_endpoint = NONE;
    clients[registered_endpoints_count].watched_pid = -1;
    return registered_endpoints_count++;
}

void rewrite_structs(int i) {
    int id = registered_endpoints_count - 1;
    for (int j = 0; j < clients[id].unread_notifications; j++) {
        clients[i].finished_notifications[j] = clients[id].finished_notifications[j];
    }
    clients[i].unread_notifications = clients[id].unread_notifications;
    for (int j = 0; j < clients[id].watchers_count; j++) {
        clients[i].watchers[j] = clients[id].watchers[j];
    }
    clients[i].watchers_count = clients[id].watchers_count;
    clients[i].watched_endpoint = clients[id].watched_endpoint;
    registered_endpoints[i] = registered_endpoints[id];
    registered_endpoints_count = id;
}

void unregister_endpoint(endpoint_t endpoint) {
    int i = id_from_endpoint(endpoint);
    if(i != -1) rewrite_structs(i);
}

int add_watch(endpoint_t watched_endpoint, endpoint_t watcher_endpoint, int user_task, pid_t watched_pid) {
    int watcher = register_endpoint(watcher_endpoint);
    int watched = register_endpoint(watched_endpoint);
    for (int i = 0; i < clients[watched].watchers_count; i++)
        if(clients[watched].watchers[i] == watcher_endpoint) return (OK);
    clients[watched].watchers[clients[watched].watchers_count] = watcher_endpoint;
    clients[watched].watchers_count++;
    if(user_task == 1) {
        clients[watcher].watched_endpoint = watched_endpoint;
        clients[watcher].watched_pid = watched_pid;
    }
    else
        clients[watcher].watched_endpoint = NONE;
    return (OK);
}

int remove_watch(endpoint_t watched_endpoint, endpoint_t watcher_endpoint) {
    int proc = -1;
    int watched = id_from_endpoint(watched_endpoint);
    if(watched == -1) return (OK);
    // printf("[FPS] %d cancels watch on: %d\n", watcher_endpoint, watched_endpoint);
    for (int i = 0; i < clients[watched].watchers_count; i++) {
        if(clients[watched].watchers[i] == watcher_endpoint) {
            proc = i;
            break;
        }
    }
    if (proc == -1) return (OK);
    clients[watched].watchers[proc] = clients[watched].watchers[--clients[watched].watchers_count];
    return (OK);
}

int handle_finished(endpoint_t proc_endpoint) {
    int process = id_from_endpoint(proc_endpoint);
    if(process == -1) return (OK);
    for (int i = 0; i < clients[process].watchers_count; i++) {
        endpoint_t watcher = clients[process].watchers[i];
        int watcher_id = id_from_endpoint(watcher);
        if(watcher_id == -1) continue;
        if(clients[watcher_id].watched_endpoint == proc_endpoint) {
            clients[watcher_id].watched_endpoint = NONE;
            clients[watcher_id].watched_pid = -1;
            message m;
            m.m_type = OK;
            sendnb(watcher, &m);
        }
        else {
            int j = clients[watcher_id].unread_notifications++;
            clients[watcher_id].finished_notifications[j] = proc_endpoint;
            notify(watcher);
        }
        // printf("[FPS] %d finished, notifying watcher: %d\n", proc_endpoint, watcher);
    }
    unregister_endpoint(proc_endpoint);
    // printf("[FPS] Finished process %d, registered endpoints count: %d\n", proc_endpoint, registered_endpoints_count);
    return (OK);
}

int handle_interrupt(endpoint_t proc) {
    int r;
    if((r = id_from_endpoint(proc)) == -1) return 0;
    
    // printf("[FPS] Interrupted process %d\n", proc );
    if(clients[r].watched_endpoint == NONE) return 0;
    int w_id = id_from_endpoint(clients[r].watched_endpoint);
    clients[r].watched_endpoint = NONE;
    clients[r].watched_pid = -1;
    if(w_id == -1) return 0; //shouldn't come here
    int wc = clients[w_id].watchers_count;
    int k;
    for(k = 0; k < wc; k++) {
        if(clients[w_id].watchers[k] == proc) break;
    }
    if(k < wc) 
        clients[w_id].watchers[k] = clients[w_id].watchers[--clients[w_id].watchers_count];
    
    message m;
    m.m_type = EINTR;
    send(proc, &m);
    return 0;
}

endpoint_t query_exit(endpoint_t proc_endpoint, int* unread) {
    int proc_id = id_from_endpoint(proc_endpoint);
    if(proc_id == -1) { 
        *unread = 0;
        return -1;
    }
    if(clients[proc_id].unread_notifications == 0) {
        *unread = -1;
        return -1;
    }
    *unread = clients[proc_id].unread_notifications - 1;
    return (clients[proc_id].finished_notifications[--clients[proc_id].unread_notifications]);
}

int waiting_for(endpoint_t watcher, int* res) {
    //printf("[FPS] Waiting for execution\n");
    int process = id_from_endpoint(watcher);
    if(process == -1 || clients[process].watched_endpoint == NONE) {
        *res = 0;
        // printf("[FPS] Process not found\n");
        return -1;
    }
    *res = 1;
    return clients[process].watched_pid;
}