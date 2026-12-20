#ifndef __LR_LD06
#define __LR_LD06

#include <stdint.h>

// credit to https://github.com/Robot-Maker-SAS/LD06 (MIT license)
// these are the structures and the statemachine allowing to decode the frame.
// The names have been changed for consistency with the rest of the library.

#define LD06_FRAME_HEADER 0x54
#define LD06_FRAME_VER_LEN 0x2C // 44
#define LD06_FRAME_POINTS_COUNT 12

struct __attribute__((packed)) lr_ld06_point
{
	uint16_t distance;
	uint8_t intensity;
};

struct __attribute__((packed)) lr_ld06_frame
{
	uint8_t header;
	uint8_t ver_len;
	uint16_t speed;
	uint16_t start_angle;
	struct lr_ld06_point point[LD06_FRAME_POINTS_COUNT];
	uint16_t end_angle;
	uint16_t timestamp;
	uint8_t crc8;
};

int lr_ld06_analysis_one(uint8_t byte, struct lr_ld06_frame *buffer_frame);

#endif
