#ifndef __LR_TASKS_H
#define __LR_TASKS_H

#include "csb_statemachine.h"

typedef float (*lr_task_cost_func)();
typedef struct csb_sm_core (*lr_task_start_func)();

struct lr_task
{
	lr_task_cost_func cost_func;
	lr_task_start_func start_func;
};

#endif
