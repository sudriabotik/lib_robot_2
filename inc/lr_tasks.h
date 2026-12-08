#ifndef __LR_TASKS_H
#define __LR_TASKS_H

typedef float (*lr_task_cost_func)();

struct lr_task
{
	lr_task_cost_func cost_func;
};


#endif
