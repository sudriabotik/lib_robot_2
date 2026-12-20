#include "lr_ld06.h"
#include "lr_ld06_360_reads.h"
#include "lr_transform.h"
#include <stddef.h>

struct lr_ld06_360_read_status lr_ld06_360_read_init()
{
	return (struct lr_ld06_360_read_status){
		.status = 0, .buffer_index = 0, .last_angle_sign_comp = 0};
}

int _append_points(struct lr_vector2f *const buffer, const size_t buffer_size,
				   struct lr_ld06_360_read_status *status)
{
	struct lr_ld06_frame frame = status->frame;
	float start_angle = status->frame.start_angle / 100.0f;
	float end_angle = status->frame.end_angle / 100.0f;
	float angle_diff = lr_normalize_angle_deg(end_angle - start_angle);

	for (int i = 0; i < LD06_FRAME_POINTS_COUNT; i++)
	{
		if (status->buffer_index >= buffer_size) return 1;
		float angle = start_angle + (angle_diff / LD06_FRAME_POINTS_COUNT) * i;
		buffer[status->buffer_index] =
			(struct lr_vector2f){.x = angle, .y = frame.point[i].distance};
	}

	return 0;
}

int lr_ld06_360_read(struct lr_vector2f *const buffer, const size_t buffer_size,
					 struct lr_ld06_360_read_status *status)
{
	if (status == NULL) { return -2; }
	if (status->buffer_index >= buffer_size) { return -1; }
	if (status->fun_get_byte == NULL) { return -3; }

	uint8_t byte;
	int r = status->fun_get_byte(&byte);

	// return early but without error if
	// there is no byte available at the moment
	if (!r) { return 0; }

	r = lr_ld06_analysis_one(byte, &status->frame);

	if (r == 1)
	{
		// one complete frame

		// extract the points in 2D space
		r = _append_points(buffer, buffer_size, status);
		if (r == 1) return 2;

		// angle checking
		if (status->status == 0)
		{
			status->initial_angle = status->frame.start_angle / 100.0f;
			status->status = 1;
		}
		else
		{
			float current_angle = status->frame.end_angle / 100.0f;
			int sign_comp =
				lr_normalize_angle_deg(current_angle - status->initial_angle) < 0;

			if (sign_comp == 0 && status->last_angle_sign_comp == 1)
			{
				// full 360 done
				// prepare another scan
				*status = lr_ld06_360_read_init();
				return 1;
			}
			status->last_angle_sign_comp = sign_comp;
		}
	}

	return 0;
}
