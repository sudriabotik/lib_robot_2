#include "lr_transform.h"

#include "cglm/call/vec2.h"
#include "cglm/types.h"
#include "cglm/vec2.h"
#include <math.h>

struct lr_vector2f lr_vector2f_add(struct lr_vector2f v1, struct lr_vector2f v2)
{ return (struct lr_vector2f){.x = v1.x + v2.x, .y = v1.y + v2.y}; }

struct lr_vector2f lr_vector2f_sub(struct lr_vector2f v1,
								   struct lr_vector2f v2)
{ return (struct lr_vector2f){.x = v1.x - v2.x, .y = v1.y - v2.y}; }

float lr_normalize_angle_rad(float angle)
{
	while (angle >= M_PI)
		angle -= 2 * M_PI;
	while (angle < M_PI)
		angle += 2 * M_PI;
	return angle;
}

float lr_normalize_angle_deg(float angle)
{
	while (angle >= 180)
		angle -= 360;
	while (angle < 180)
		angle += 360;
	return angle;
}

struct lr_vector2f lr_normalize_dir(struct lr_vector2f dir)
{
	glm_vec2_normalize((float *)&dir);
	return dir;
}

float lr_dir_to_angle(struct lr_vector2f dir) { return atan2f(dir.y, dir.x); }

struct lr_vector2f lr_angle_to_dir(float angle)
{ return (struct lr_vector2f){.x = cos(angle), .y = sin(angle)}; }

struct lr_spacestate2D lr_set_pos_update_acc(struct lr_transform2D base,
											 struct lr_transform2D pos,
											 float delta_time)
{
	struct lr_transform2D accel;
	glm_vec2_sub((float*)&pos, (float*)&base, (float*)&accel.origin);
	glm_vec2_scale((float*)&accel.origin, delta_time, (float*)&accel.origin);

	accel.rotation = (base.rotation - pos.rotation) * delta_time;

	return (struct lr_spacestate2D) {.pos = pos, .acc = accel};
}
