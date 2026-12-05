#ifndef __LR_MATH_FUNC_H
#define __LR_MATH_FUNC_H

/**
 * @file lr_mathfunc.h
 *
 * A few structs and function to generate curves.
 */

struct lr_trapezium
{
	// the slope of the slanted side of the trapezium
	float slope;
	// the height
	float height;
	float base_length;
	// the value that is the middle of the base side.
	float half;
	// the value at which the end slope starts.
	float end_slope_start;
	// the value at which the start slope ends.
	float start_slope_end;
};

struct lr_trapezium lr_mathfunc_gen_trapezium_gen(float height,
												  float base_length,
												  float slope_length);

float lr_mathfunc_trapezium_eval(float t, struct lr_trapezium trapezium);

/**
 * A curve that represents the integral of a trapezium
 */
struct lr_inttrapezium
{
	/** Whether or not there is time to reach the max speed without overshooting
	 * the distance. In other words, whether or not the steady speed state is
	 * reachable.
	 */
	int overlap;

	float dist;
	float top_speed;
	float accel;

	/** The length of the two curved parts at the end of the function */
	float l1;
	/** The length of the straight part in the middle of the function */
	float l2;

	/** The final value of the end of first curved part */
	float c1;
	/** The final value at the end of the straight part */
	float c2;

	// used to output negative values if the distance is negative (TEMP)
	float multiplier;
};

/**
 * @brief Generate a curve of the integral of a trapezium.
 * This curve can be evaluated over time to have a smooth distance travel.
 *
 * @note Use any accel / speed / distance / time units as long as they are
 * coherent with each other. \n Example : mm/s^2, mm/s, mm and s Acceleration
 * and speed are always positive values, while distance can be negative.
 */
struct lr_inttrapezium
lr_mathfunc_inttrapezium_gen(float accel, float top_speed, float dist);

float lr_mathfunc_inttrapezium_eval(float t,
									struct lr_inttrapezium inttrapezium);

#endif
