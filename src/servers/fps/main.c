#include "inc.h"	
#include <minix/endpoint.h>

endpoint_t who_e;	/* caller's proc number */
int callnr;		/* system call number */
message m_in;              

static void get_work(message *m_ptr);
static void reply(endpoint_t whom, message *m_ptr);

/* SEF functions and variables. */
static void sef_local_startup(void);

/*===========================================================================*
 *				main                                         *
 *===========================================================================*/
int main(int argc, char **argv)
{
 
  /* SEF local startup. */
  env_setargs(argc, argv);
  sef_local_startup();
  message m;
  m.m_type = FPS_INIT;
  if(sendrec(PM_PROC_NR, &m) != OK) return -1;
  // printf("init\n");
  /* Main loop - get work and do it, forever. */         
  while (TRUE) {              

      /* Wait for incoming message, sets 'callnr' and 'who'. */
      get_work(&m_in);
      int result;   
      switch (callnr) {
        case FPS_WATCH_USER:
        case FPS_WATCH_SYSTEM:
          result = message_watch(&m_in, who_e);
        break;
        case FPS_CANCEL:
          result = message_cancel_watch(&m_in, who_e);
        break;
        case FPS_FINISHED:
          result = message_finished(&m_in);
        break;
        case FPS_INTERRUPT:
          result = message_interrupt(&m_in);
        break;
        case FPS_QUERY:
          result = message_query(&m_in, who_e);
        break;
        case FPS_WAITING_FOR:
          result = message_waiting_for(&m_in);
        break;
        default:
          result = EBADMSG;
        break;
      }
      /* Finally send reply message, unless disabled. */
      if (result != EDONTREPLY) {
          m_in.m_type = result;  		/* build reply message */
	        reply(who_e, &m_in);		/* send it away */
      }
  }
  return(OK);				/* shouldn't come here */
}

int sef_cb_init_fresh(int UNUSED(type), sef_init_info_t *info);

/*===========================================================================*
 *			       sef_local_startup			     *
 *===========================================================================*/
static void sef_local_startup()
{
  sef_setcb_init_fresh(sef_cb_init_fresh);
  sef_setcb_init_restart(sef_cb_init_fail);
  sef_startup();
}

/*===========================================================================*
 *				get_work                                     *
 *===========================================================================*/
static void get_work(
  message *m_ptr			/* message buffer */
)
{
    int status = sef_receive(ANY, m_ptr);   /* blocks until message arrives */
    if (OK != status)
        panic("failed to receive message!: %d", status);
    who_e = m_ptr->m_source;        /* message arrived! set sender */
    callnr = m_ptr->m_type;       /* set function call number */
}

/*===========================================================================*
 *				reply					     *
 *===========================================================================*/
static void reply(
  endpoint_t who_e,			/* destination */
  message *m_ptr			/* message buffer */
)
{
    int s = sendnb(who_e, m_ptr);    /* send the message */
    if (OK != s)
        printf("FPS: unable to send reply to %d: %d\n", who_e, s);
}

int sef_cb_init_fresh(int UNUSED(type), sef_init_info_t *info) {
  return (OK);
}