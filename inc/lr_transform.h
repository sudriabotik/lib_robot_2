#ifndef __LR_TRANSFORM_H
#define __LR_TRANSFORM_H

/**
 * @file lr_transform.h
 *
 * All calculations are done the trigonometric way.
 * Rotation positive direction is trigonometric.
 * Angles are in radians.
 * Rotation of 0 is facing x positive.
 * Rotation of pi/2 is facing y positive.
 * ect
 */

struct __attribute__((packed)) lr_vector2f
{
	float x;
	float y;
};

struct lr_transform2D
{
	struct lr_vector2f origin;
	float rotation;
};

struct lr_spacestate2D
{
	struct lr_transform2D pos;
	struct lr_transform2D acc;
};

struct lr_vector2f lr_vector2f_add(struct lr_vector2f v1,
								   struct lr_vector2f v2);
struct lr_vector2f lr_vector2f_sub(struct lr_vector2f v1,
								   struct lr_vector2f v2);

float lr_normalize_angle_rad(float angle);
float lr_normalize_angle_deg(float angle);
struct lr_vector2f lr_normalize_dir(struct lr_vector2f dir);

float lr_dir_to_angle(struct lr_vector2f dir);
struct lr_vector2f lr_angle_to_dir(float angle);

struct lr_spacestate2D lr_set_pos_update_acc(struct lr_transform2D base,
											 struct lr_transform2D pos,
											 float delta_time);

#endif
