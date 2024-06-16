#pragma once

#include <X11/Xlib.h>

typedef struct
{
	Display*   display;
	Screen*    screen;
	Visual*    visual;
	Window     window;
	GC         gc;
	XImage*    image;
	uint8_t*   image_date;
	int32_t    bytes_per_line;
	uint8_t*   output_screen;
	uint32_t   output_pitch;
	Colormap   cmap;
	Cursor     point_cursor;
	Cursor     cross_hair_cursor;
	XColor     colors[256];
	bool       pseudo;
	bool       grayscale;
	bool       image_needs_scaling;
	int32_t    ScreenDepth;
	int32_t    window_width;
	int32_t    window_height;
	uint32_t   RedShift;
	uint32_t   BlueShift;
	uint32_t   GreenShift;
	uint32_t   green_size;
	int32_t    mouse_x;
	int32_t    mouse_y;
	uint32_t   mouse_buttons;
	bool       mod1_pressed;
	bool       superscope;
	XRectangle box;
	XRectangle old_box;
	XColor     fixed_colours[256];
	uint8_t    palette[0x10000];
} GUIData;

extern GUIData GUI;
