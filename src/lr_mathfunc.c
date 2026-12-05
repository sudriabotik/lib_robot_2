#include "lr_mathfunc.h"

#include <math.h>

struct lr_trapezium lr_mathfunc_gen_trapezium_gen(float height,
												  float base_length,
												  float slope_length)
{
	struct lr_trapezium trapezium = {.half = base_length / 2,
									 .height = height,
									 .base_length = base_length,
									 .slope = height / slope_length,
									 .start_slope_end = slope_length,
									 .end_slope_start =
										 base_length - slope_length};

	return trapezium;
}

float lr_mathfunc_trapezium_eval(float t, struct lr_trapezium trapezium)
{
	if (t < 0) return 0;
	if (t > trapezium.base_length) return 0;

	if (t < trapezium.half / 2)
	{
		if (t < trapezium.start_slope_end) return t * trapezium.slope;
		else return trapezium.height;
	}
	else
	{
		if (t > trapezium.end_slope_start)
			return trapezium.height -
				   (t - trapezium.end_slope_start) * trapezium.slope;
		else return trapezium.height;
	}
}

float eval_position_slope_f1(float t, struct lr_inttrapezium func)
{ return ((t * t) / 2) * func.accel; }

float eval_position_slope_f2(float t, struct lr_inttrapezium func)
{ return func.c1 + (t - func.l1) * func.top_speed; }

float eval_position_slope_f3(float t, struct lr_inttrapezium func)
{
	return func.c2 + (t - func.l1 - func.l2) * func.top_speed -
		   (((t - func.l1 - func.l2) * (t - func.l1 - func.l2)) / 2 *
			func.accel);
}

float eval_position_slope_f3_overlap(float t, struct lr_inttrapezium func)
{
	return ((func.l1 * 2 * t) - ((t * t) / 2) - (func.l1 * func.l1)) *
		   func.accel;
}

struct lr_inttrapezium lr_mathfunc_inttrapezium_gen(float accel, float top_speed,
											   float dist)
{
	struct lr_inttrapezium func;

	func.accel = fabs(accel);
	func.top_speed = fabs(top_speed);
	func.dist = dist;

	// first, verify if there is enough distance and acceleration to reach the
	// max speed

	// the time length of the acceleration/deceleration parts of the function
	// necessary to reach the top speed.
	func.l1 = top_speed / accel;

	// the distance travelled during these TWO parts.
	float d1 = (func.top_speed * func.top_speed) / (func.accel);

	// check if it is more that the requested distance.
	if (d1 > func.dist)
	{
		// no steady speed part to the function
		func.overlap = 1;

		func.l1 = sqrtf(fabs(func.dist) / func.accel);
		func.l2 = func.l1 * 2; // the end of the deceleration slope, after which
							   // the func becomes constant
	}
	else
	{
		// there is a steady speed part in the function
		func.overlap = 0;

		func.l2 = (fabs(dist) - (func.l1 * func.l1) * accel) / top_speed;

		func.c1 = eval_position_slope_f1(func.l1, func);
		func.c2 = eval_position_slope_f2(func.l1 + func.l2, func);
	}

	if (dist < 0) func.multiplier = -1;
	else func.multiplier = 1;

	return func;
}

float lr_mathfunc_inttrapezium_eval(float t, struct lr_inttrapezium func)
{
	if (t < 0) return 0;

	switch (func.overlap)
	{
		case 0:
			if (t < func.l1)
				return eval_position_slope_f1(t, func) * func.multiplier;
			else if (t < func.l1 + func.l2)
				return eval_position_slope_f2(t, func) * func.multiplier;
			else if (t < 2 * func.l1 + func.l2)
				return eval_position_slope_f3(t, func) * func.multiplier;
			else
				return eval_position_slope_f3(2 * func.l1 + func.l2, func) *
					   func.multiplier;
			break;

		case 1:
			if (t < func.l1)
				return eval_position_slope_f1(t, func) * func.multiplier;
			else if (t < func.l2)
				return eval_position_slope_f3_overlap(t, func) *
					   func.multiplier;
			else return func.dist;
			break;
	}

	return 0; // should not be reached ever, but put there to avoid warnings
}
