endpoint_t _get_fps_endpoint();
int wait_exit(pid_t p);

int watch_exit(endpoint_t p);
int cancel_watch_exit(endpoint_t p);
int query_exit(endpoint_t *epp);
