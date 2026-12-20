#ifndef __LR_LD06_360_READS_H
#define __LR_LD06_360_READS_H

#include <stddef.h>
#include <stdint.h>

#include "lr_ld06.h"
#include "lr_transform.h"

/// Should return 1 if we could get a byte, 0 otherwise.
typedef int (*lr_fun_get_next_byte)(uint8_t *out_byte);

struct lr_ld06_360_read_status
{
	int status;
	// the angle at which the read begun
	float initial_angle;

	// stores the sign of the shortest angle between
	// the initial_angle and the current one.
	// If it goes from 1 to 0, the 360 is complete.
	int last_angle_sign_comp;

	lr_fun_get_next_byte fun_get_byte;

	size_t buffer_index;

	struct lr_ld06_frame frame;
};

/**
 * Prepare the struct
 */
struct lr_ld06_360_read_status lr_ld06_360_read_init();

/**
 * Fill the buffer with {angle, distance} measurements from the lidar,
 * until the buffer is full or a full 360 scan is done.
 * (Note that the points data may contain a bit more than 360 degrees)
 * @param buffer the buffer that will be filled
 * @param buffer_size yes
 * @param status make sure to assign the value with lr_ld06_360_read_init 
 * before the first call.
 * @returns 1 on full 360,
 * 2 if the buffer is full,
 * 0 if ongoing,
 * negative on error.
 */
int lr_ld06_360_read(struct lr_vector2f *const buffer,
					 const size_t buffer_size,
					 struct lr_ld06_360_read_status *status);

#endif
