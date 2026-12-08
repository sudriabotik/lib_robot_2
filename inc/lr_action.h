#ifndef __LR_ACTION_H
#define __LR_ACTION_H

// define elsewhere

typedef int (*lr_action_start)(void *);
typedef int (*lr_action_stop)(void *);

struct lr_action
{
	lr_action_start start_func;
};

#endif
