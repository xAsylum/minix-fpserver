#ifndef _DS_PROTO_H
#define _DS_PROTO_H

/* Function prototypes. */

/* main.c */
int main(int argc, char **argv);

/* watch.c */
int add_watch(endpoint_t watched, endpoint_t watcher, int user_task, pid_t watched_pid);
int remove_watch(endpoint_t watched, endpoint_t watcher);
int handle_finished(endpoint_t process);
int handle_interrupt(endpoint_t process);
int query_exit(endpoint_t proc_id, endpoint_t* unread);
int waiting_for(endpoint_t watcher, int* res);

/* messages.c */
int message_watch(message* m_ptr, endpoint_t watcher);
int message_finished(message* m_ptr);
int message_cancel_watch(message* m_ptr, endpoint_t watcher);
int message_interrupt(message* m_ptr);
int message_query(message* m_ptr, endpoint_t watcher);
int message_waiting_for(message* m_ptr);
#endif
