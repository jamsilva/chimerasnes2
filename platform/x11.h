#ifndef _x11_h_
#define _x11_h_

#include <X11/Xlib.h>

typedef struct
{
	Display*   display;
	Screen*    screen;
	int32_t        screen_num;
	Visual*    visual;
	Window     window;
	GC         gc;
	XImage*    image;
	uint8_t*     image_date;
	int32_t        bytes_per_line;
	int32_t        bytes_per_pixel;
	uint8_t*     output_screen;
	uint32_t     output_pitch;
	uint8_t*     interpolated_screen;
	uint8_t*     delta_screen;
	Colormap   cmap;
	Cursor     point_cursor;
	Cursor     cross_hair_cursor;
	XColor     colors[256];
	bool      pseudo;
	bool      grayscale;
	uint8_t      interpolate;
	bool      image_needs_scaling;
	bool      scale;
	int32_t        ScreenDepth;
	int32_t        window_width;
	int32_t        window_height;
	int32_t        last_snes_width;
	int32_t        last_snes_height;
	uint32_t     RedShift;
	uint32_t     BlueShift;
	uint32_t     GreenShift;
	uint32_t     red_size;
	uint32_t     green_size;
	uint32_t     blue_size;
	int32_t        mouse_x;
	int32_t        mouse_y;
	uint32_t     mouse_buttons;
	bool      mod1_pressed;
	bool      superscope;
	uint32_t     superscope_turbo;
	uint32_t     superscope_pause;
	XRectangle box;
	XRectangle old_box;

	XColor fixed_colours[256];
	uint8_t  palette[0x10000];
	char   info_string[256];
	void*  to_free[6];

	int32_t FilterMethod;

	uint32_t FlipCounter;
	uint32_t NumFlipFrames;
} GUIData;

extern GUIData GUI;
#endif
