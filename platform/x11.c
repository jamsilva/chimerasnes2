#include "chisnes.h"
#include "memmap.h"
#include "ppu.h"
#include "gfx.h"
#include "display.h"
#include "apu.h"
#include "soundux.h"
#include "x11.h"
#include "apu.h"
#include "new/apu.h"
#include "cpuexec.h"

#include "new/config.h"
#include "new/input.h"
#include "new/libretro.h"

#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <X11/cursorfont.h>

GUIData GUI;
extern uint32_t FrameTime;

void Scale16(int32_t width, int32_t height);
void Convert16To8(int32_t width, int32_t height);
void Convert16To24(int32_t width, int32_t height);
void Convert16To24Packed(int32_t width, int32_t height);
void SetupImage();

const uint32_t safety = 32;
uint8_t* ScreenBufs[] = {NULL, NULL, NULL, NULL};
uint8_t Palette[0x10000];
uint16_t keys[8];
uint16_t mouse[2];

void  DeinitDisplay()
{
	TextMode();

	if (GUI.image)
	{
		XDestroyImage(GUI.image);
		GUI.image = NULL;
	}

	XSync(GUI.display, False);
	XCloseDisplay(GUI.display);

	for (int32_t i = 0; i < 4; i++)
	{
		if (!ScreenBufs[i])
			continue;

		free(ScreenBufs[i]);
		ScreenBufs[i] = NULL;
	}
}

void SetSpeedPercentage(unsigned p)
{
	uint32_t normalSpeed = Settings.PAL ? Settings.FrameTimePAL : Settings.FrameTimeNTSC;
	FrameTime = normalSpeed * 100 / p;
	int64_t time_ratio = ((int64_t) RATE_64K) * RESAMPLER_STEPS / (SNES_SAMPLE_RATE * (p / 100) * 2);
	resampler_time_ratio_steps(time_ratio);
}

void InitDisplay(int32_t, char**)
{
	ScreenBufs[0] = (uint8_t*) malloc(safety +  EXT_PITCH       * EXT_HEIGHT);
	ScreenBufs[1] = (uint8_t*) malloc(safety +  EXT_PITCH       * EXT_HEIGHT);
	ScreenBufs[2] = (uint8_t*) malloc(safety + (EXT_PITCH >> 1) * EXT_HEIGHT);
	ScreenBufs[3] = (uint8_t*) malloc(safety + (EXT_PITCH >> 1) * EXT_HEIGHT);

	for (int32_t i = 0; i < 4; i++)
	{
		if (ScreenBufs[i])
			continue;

		_exit(1);
	}

	GFX.Screen     = ScreenBufs[0] + safety;
	GFX.SubScreen  = ScreenBufs[1] + safety;
	GFX.ZBuffer    = ScreenBufs[2] + safety;
	GFX.SubZBuffer = ScreenBufs[3] + safety;
	GFX.Pitch      = EXT_PITCH;

	if (!(GUI.display = XOpenDisplay(NULL)))
		_exit(1);

	GUI.screen        = DefaultScreenOfDisplay(GUI.display);
	GUI.visual        = DefaultVisualOfScreen(GUI.screen);
	GUI.window_width  = IMAGE_WIDTH;
	GUI.window_height = IMAGE_HEIGHT;
	XVisualInfo  plate;
	XVisualInfo* matches;
	int32_t      count;
	plate.visualid = XVisualIDFromVisual(GUI.visual);
	matches        = XGetVisualInfo(GUI.display, VisualIDMask, &plate, &count);

	if (!count)
		_exit(1);

	GUI.ScreenDepth = matches[0].depth;

	if ((GUI.ScreenDepth != 8 && GUI.ScreenDepth != 15 && GUI.ScreenDepth != 16 && GUI.ScreenDepth != 24) || (matches[0].class != PseudoColor && matches[0].class != TrueColor && matches[0].class != GrayScale))
		_exit(1);

	GUI.pseudo    = matches[0].class == PseudoColor || matches[0].class == GrayScale;
	GUI.grayscale = matches[0].class == GrayScale;

	if (GUI.ScreenDepth != 8 || !GUI.pseudo)
	{
		GUI.RedShift   = ffs(matches[0].red_mask) - 1;
		GUI.GreenShift = ffs(matches[0].green_mask) - 1;
		GUI.BlueShift  = ffs(matches[0].blue_mask) - 1;
		GUI.green_size = matches[0].green_mask >> GUI.GreenShift;

		if (GUI.ScreenDepth == 16 && GUI.green_size == 63)
			GUI.GreenShift++;
	}

	XFree((char*) matches);
	int32_t l = 0;
	int32_t i;

	for (i = 0; i < 6; i++)
	{
		int32_t r = (i * 31) / (6 - 1);

		for (int32_t j = 0; j < 6; j++)
		{
			int32_t g = (j * 31) / (6 - 1);

			for (int32_t k = 0; k < 6; k++)
			{
				int32_t b = (k * 31) / (6 - 1);

				GUI.fixed_colours[l].red    = r;
				GUI.fixed_colours[l].green  = g;
				GUI.fixed_colours[l++].blue = b;
			}
		}
	}

	int* color_diff = malloc(sizeof(int) * 0x10000);
	int32_t  diffr, diffg, diffb, maxdiff = 0, won = 0, lost;
	int32_t  r, d = 8;

	for (r = 0; r <= (int32_t) MAX_RED; r++)
	{
		int32_t cr, g, q;
		int32_t k = 6 - 1;
		cr    = (r * k) / MAX_RED;
		q     = (r * k) % MAX_RED;

		if (q > d && cr < k)
			cr++;

		diffr = abs(cr * k - r);

		for (g = 0; g <= (int32_t) MAX_GREEN; g++)
		{
			int32_t cg, b;
			k  = 6 - 1;
			cg = (g * k) / MAX_GREEN;
			q  = (g * k) % MAX_GREEN;

			if (q > d && cg < k)
				cg++;

			diffg = abs(cg * k - g);

			for (b = 0; b <= (int32_t) MAX_BLUE; b++)
			{
				int32_t cb;
				int32_t rgb = BUILD_PIXEL2(r, g, b);
				k  = 6 - 1;
				cb = (b * k) / MAX_BLUE;
				q  = (b * k) % MAX_BLUE;

				if (q > d && cb < k)
					cb++;

				diffb            = abs(cb * k - b);
				GUI.palette[rgb] = (cr * 6 + cg) * 6 + cb;
				color_diff[rgb]  = diffr + diffg + diffb;

				if (color_diff[rgb] > maxdiff)
					maxdiff = color_diff[rgb];
			}
		}
	}

	while (maxdiff > 0 && l < 256)
	{
		int32_t newmaxdiff = 0;
		lost = 0;
		won++;

		for (r = MAX_RED; r >= 0; r--)
		{
			int32_t g;

			for (g = MAX_GREEN; g >= 0; g--)
			{
				int32_t b;

				for (b = MAX_BLUE; b >= 0; b--)
				{
					int32_t rgb = BUILD_PIXEL2(r, g, b);

					if (color_diff[rgb] == maxdiff)
					{
						if (l >= 256)
							lost++;
						else
						{
							GUI.fixed_colours[l].red   = r;
							GUI.fixed_colours[l].green = g;
							GUI.fixed_colours[l].blue  = b;
							GUI.palette[rgb]           = l;
							l++;
						}

						color_diff[rgb] = 0;
					}
					else if (color_diff[rgb] > newmaxdiff)
						newmaxdiff = color_diff[rgb];
				}
			}
		}

		maxdiff = newmaxdiff;
	}

	free(color_diff);
	XSetWindowAttributes attrib;
	attrib.background_pixel = BlackPixelOfScreen(GUI.screen);
	GUI.window              = XCreateWindow(GUI.display, RootWindowOfScreen(GUI.screen), (WidthOfScreen(GUI.screen) - GUI.window_width) / 2, (HeightOfScreen(GUI.screen) - GUI.window_height) / 2, GUI.window_width, GUI.window_height, 0, GUI.ScreenDepth, InputOutput, GUI.visual, CWBackPixel, &attrib);
	Atom atom = XInternAtom(GUI.display, "WM_DELETE_WINDOW", False);
	XSetWMProtocols(GUI.display, GUI.window, &atom, 1);
	static XColor bg;
	static XColor fg;
	static char   data[8] = { 0x01 };
	Pixmap bitmap    = XCreateBitmapFromData(GUI.display, GUI.window, data, 8, 8);
	GUI.point_cursor = XCreatePixmapCursor(GUI.display, bitmap, bitmap, &fg, &bg, 0, 0);
	XDefineCursor(GUI.display, GUI.window, GUI.point_cursor);
	GUI.cross_hair_cursor = XCreateFontCursor(GUI.display, XC_crosshair);
	GUI.gc                = DefaultGCOfScreen(GUI.screen);
	XSizeHints Hints;
	XWMHints   WMHints;
	memset((void*) &Hints, 0, sizeof(XSizeHints));
	memset((void*) &WMHints, 0, sizeof(XWMHints));
	Hints.flags     = PSize | PMinSize;
	Hints.min_width = Hints.base_width = SNES_WIDTH;
	Hints.min_height = Hints.base_height = SNES_HEIGHT_EXTENDED;
	WMHints.input                        = True;
	WMHints.flags                        = InputHint;
	XSetWMHints(GUI.display, GUI.window, &WMHints);
	XSetWMNormalHints(GUI.display, GUI.window, &Hints);
	XSelectInput(GUI.display, GUI.window, FocusChangeMask | ExposureMask | KeyPressMask | KeyReleaseMask | StructureNotifyMask | ButtonPressMask | ButtonReleaseMask);

	if (GUI.pseudo)
	{
		GUI.cmap = XCreateColormap(GUI.display, GUI.window, GUI.visual, True);
		XSetWindowColormap(GUI.display, GUI.window, GUI.cmap);

		for (i = 0; i < 256; i++)
		{
			GUI.colors[i].red = GUI.colors[i].green = GUI.colors[i].blue = 0;
			GUI.colors[i].pixel                                          = i;
			GUI.colors[i].flags                                          = DoRed | DoGreen | DoBlue;
		}

		XStoreColors(GUI.display, GUI.cmap, GUI.colors, 256);
	}

	XMapRaised(GUI.display, GUI.window);
	XClearWindow(GUI.display, GUI.window);
	SetupImage();
}

void SetupImage()
{
	int32_t image_width  = GUI.window_width;
	int32_t image_height = GUI.window_height;

	if (image_width < IMAGE_WIDTH)
		image_width = IMAGE_WIDTH;

	if (image_height < IMAGE_HEIGHT)
		image_height = IMAGE_HEIGHT;

	GUI.image_needs_scaling = true;

	if (GUI.image)
	{
		XDestroyImage(GUI.image);
		GUI.image = NULL;
	}

	GUI.image = XCreateImage(GUI.display, GUI.visual, GUI.ScreenDepth, ZPixmap, 0, (char*) NULL, image_width, image_height, BitmapUnit(GUI.display), 0);
	GUI.image->data = (char*) malloc(image_height * GUI.image->bytes_per_line);
	GUI.image->byte_order = LSBFirst;

	if ((uint8_t*) GUI.image->data != (uint8_t*) GFX.Screen)
		memset(GUI.image->data, 0, GUI.image->bytes_per_line * GUI.image->height);

	GUI.image_date     = (uint8_t*) GUI.image->data;
	GUI.bytes_per_line = GUI.image->bytes_per_line;
}

void ProcessEvents(void)
{
	XEvent event;

	while (XPending(GUI.display))
	{
		XNextEvent(GUI.display, &event);
		int32_t key = XKeycodeToKeysym(GUI.display, event.xkey.keycode, 0);
		bool pressed;

		switch (event.type)
		{
			case KeyPress:
				pressed = true;
				break;
			case KeyRelease:
				pressed = false;
				break;
			case FocusOut:
				XAutoRepeatOn(GUI.display);
				/* fall through */
			case FocusIn:
				XFlush(GUI.display);
				continue;
			case ConfigureNotify:
				if (event.xany.window != GUI.window || (GUI.window_width == event.xconfigure.width && GUI.window_height == event.xconfigure.height))
					continue;

				GUI.window_width     = event.xconfigure.width;
				GUI.window_height    = event.xconfigure.height;
				IPPU.RenderThisFrame = true;
				SetupImage();
				continue;
			case ClientMessage:
				if (event.xclient.message_type == XInternAtom(GUI.display, "WM_PROTOCOLS", True) && event.xclient.data.l[0] == XInternAtom(GUI.display, "WM_DELETE_WINDOW", True))
					Exit();

				continue;
			default:
				continue;
		}

		switch (key)
		{
			case XK_Up:
				SET_VALUE_OF_BITS(keys[0], pressed, BIT_AT(RETRO_DEVICE_ID_JOYPAD_UP));
				break;
			case XK_Down:
				SET_VALUE_OF_BITS(keys[0], pressed, BIT_AT(RETRO_DEVICE_ID_JOYPAD_DOWN));
				break;
			case XK_Left:
				SET_VALUE_OF_BITS(keys[0], pressed, BIT_AT(RETRO_DEVICE_ID_JOYPAD_LEFT));
				break;
			case XK_Right:
				SET_VALUE_OF_BITS(keys[0], pressed, BIT_AT(RETRO_DEVICE_ID_JOYPAD_RIGHT));
				break;
			case XK_z:
				SET_VALUE_OF_BITS(keys[0], pressed, BIT_AT(RETRO_DEVICE_ID_JOYPAD_B));
				break;
			case XK_x:
				SET_VALUE_OF_BITS(keys[0], pressed, BIT_AT(RETRO_DEVICE_ID_JOYPAD_A));
				break;
			case XK_a:
				SET_VALUE_OF_BITS(keys[0], pressed, BIT_AT(RETRO_DEVICE_ID_JOYPAD_Y));
				break;
			case XK_s:
				SET_VALUE_OF_BITS(keys[0], pressed, BIT_AT(RETRO_DEVICE_ID_JOYPAD_X));
				break;
			case XK_Shift_R:
				SET_VALUE_OF_BITS(keys[0], pressed, BIT_AT(RETRO_DEVICE_ID_JOYPAD_SELECT));
				break;
			case XK_Return:
				SET_VALUE_OF_BITS(keys[0], pressed, BIT_AT(RETRO_DEVICE_ID_JOYPAD_START));
				break;
			case XK_q:
				SET_VALUE_OF_BITS(keys[0], pressed, BIT_AT(RETRO_DEVICE_ID_JOYPAD_L));
				break;
			case XK_w:
				SET_VALUE_OF_BITS(keys[0], pressed, BIT_AT(RETRO_DEVICE_ID_JOYPAD_R));
				break;
			case XK_2:
			case XK_3:
			case XK_4:
			case XK_5:
			case XK_6:
			case XK_7:
			case XK_8:
				SET_VALUE_OF_BITS(keys[key - XK_1], pressed, BIT_AT(RETRO_DEVICE_ID_JOYPAD_UP));
				break;
			case XK_9:
				SET_VALUE_OF_BITS(mouse[0], pressed, BIT_AT(RETRO_DEVICE_ID_MOUSE_LEFT));
				break;
			case XK_0:
				SET_VALUE_OF_BITS(mouse[0], pressed, BIT_AT(RETRO_DEVICE_ID_MOUSE_RIGHT));
				break;
			/* Specials */
			case XK_backslash:
				SetSpeedPercentage(pressed ? 1500 : 100);
				break;
			case XK_p:
				if (pressed)
					Settings.Paused = !Settings.Paused;

				break;
			case XK_Escape:
				Exit();
				break;
			case XK_o:
				Reset(false);
				break;
			default:
				break;
		}
	}
}

int16_t InputState(unsigned port, unsigned device, unsigned index, unsigned id)
{
	(void) index;

	if (port > 8)
		return 0;

	if (device == DEV_MOUSE)
		return mouse[0] & BIT_AT(id);

	return keys[port] & BIT_AT(id);
}

void DoRefreshScreen(const void* data, unsigned snes_width, unsigned snes_height, size_t pitch)
{
	int32_t width   = snes_width;
	int32_t height  = snes_height;
	int32_t cheight = (height > SNES_HEIGHT_EXTENDED) ? SNES_HEIGHT_EXTENDED * 2 : SNES_HEIGHT_EXTENDED;
	GUI.output_screen = data;
	GUI.output_pitch  = pitch;
	width             = snes_width;
	height            = snes_height;
	cheight           = (height > SNES_HEIGHT_EXTENDED) ? SNES_HEIGHT_EXTENDED << 1 : SNES_HEIGHT_EXTENDED;

	if (GUI.image_needs_scaling)
	{
		GUI.box.x = 0;
		GUI.box.y = 0;
	}
	else
	{
		GUI.box.x = (GUI.window_width - width) / 2;
		GUI.box.y = (GUI.window_height - cheight) / 2;
	}

	if ((GUI.ScreenDepth != 15 && GUI.ScreenDepth != 16) || GUI.image_needs_scaling)
	{
		switch (GUI.ScreenDepth)
		{
			case 8:
				Convert16To8(width, height);
				break;
			case 15:
			case 16:
				Scale16(width, height);
				break;
			case 32:
			case 24:
				if (GUI.image->bits_per_pixel == 32)
					Convert16To24(width, height);
				else
					Convert16To24Packed(width, height);

				break;
		}
	}

	if (GUI.image_needs_scaling)
	{
		GUI.box.width  = GUI.window_width;
		GUI.box.height = GUI.window_height;
	}
	else
	{
		GUI.box.width  = width;
		GUI.box.height = height;
	}

	XPutImage(GUI.display, GUI.window, GUI.gc, GUI.image, 0, 0, GUI.box.x, GUI.box.y, GUI.box.width, GUI.box.height);

	if (GUI.box.x != GUI.old_box.x || GUI.box.y != GUI.old_box.y || GUI.box.width != GUI.old_box.width || GUI.box.height != GUI.old_box.height)
	{
		// If the rendered image has changed size/position clear any areas of the
		// screen that should now be border
		Region old_box = XCreateRegion();
		Region new_box = XCreateRegion();
		XUnionRectWithRegion(&GUI.old_box, old_box, old_box);
		XUnionRectWithRegion(&GUI.box, new_box, new_box);
		XSubtractRegion(old_box, new_box, old_box);

		if (!XEmptyRegion(old_box))
		{
			Window window = GUI.window;
			XRectangle clip;
			XClipBox(old_box, &clip);
			XSetRegion(GUI.display, GUI.gc, old_box);
			XSetForeground(GUI.display, GUI.gc, GUI.ScreenDepth == 8 ? 0 : BlackPixelOfScreen(GUI.screen));
			XFillRectangle(GUI.display, window, GUI.gc, clip.x, clip.y, clip.width, clip.height);
			XSetClipMask(GUI.display, GUI.gc, None);
		}

		XDestroyRegion(new_box);
		XDestroyRegion(old_box);
		GUI.old_box = GUI.box;
	}

	Window root, child;
	int32_t root_x, root_y;
	int32_t x, y;
	uint32_t mask;

	// Use QueryPointer to sync X server and as a side effect also gets
	// current pointer position for SNES mouse emulation.
	XQueryPointer(GUI.display, GUI.window, &root, &child, &root_x, &root_y, &x, &y, &mask);

	if (Settings.ControllerOption == SNES_SUPERSCOPE)
	{
		if (!GUI.superscope)
		{
			XDefineCursor(GUI.display, GUI.window, GUI.cross_hair_cursor);
			GUI.superscope = true;
		}
	}
	else if (GUI.superscope)
	{
		XDefineCursor(GUI.display, GUI.window, GUI.point_cursor);
		GUI.superscope = false;
	}
	if (x >= 0 && y >= 0 && GUI.window_width && y < GUI.window_height)
	{
		GUI.mouse_x = x * width / GUI.window_width; /* Scale to SNES's. */
		GUI.mouse_y = y * height / GUI.window_height;

		if (mask & Mod1Mask)
		{
			if (!GUI.mod1_pressed)
			{
				GUI.mod1_pressed = true;
				XDefineCursor(GUI.display, GUI.window, GUI.cross_hair_cursor);
			}
		}
		else if (GUI.mod1_pressed)
		{
			GUI.mod1_pressed = false;

			if (!GUI.superscope)
				XDefineCursor(GUI.display, GUI.window, GUI.point_cursor);
		}

		GUI.mouse_buttons = ((mask & 0x100) >> 8) | ((mask & 0x200) >> 7) | ((mask & 0x400) >> 9) | ((mask & 0x800) >> 8);
	}
}

void KeyboardSetup() /* Keyboard setup and callbacks set upon program start. */
{
	memset(keys, 0, sizeof(keys));
	memset(mouse, 0, sizeof(mouse));
	retro_set_input_state(&InputState);
	retro_set_video_refresh(&DoRefreshScreen);
	retro_set_controller_port_device(0, DEV_JOYPAD);
	//retro_set_controller_port_device(0, DEV_MOUSE);
	//retro_set_controller_port_device(0, DEV_MULTITAP);
	//retro_set_controller_port_device(0, DEV_SUPERSCOPE);
	//retro_set_controller_port_device(0, DEV_JUSTIFIER);
	//retro_set_controller_port_device(0, DEV_MACSRIFLE);
	//retro_set_controller_port_device(1, DEV_JOYPAD);
	retro_set_controller_port_device(1, DEV_MOUSE);
	//retro_set_controller_port_device(1, DEV_MULTITAP);
	//retro_set_controller_port_device(1, DEV_JUSTIFIER);

	for (uint8_t i = 2; i < 8; i++)
		retro_set_controller_port_device(i, DEV_JOYPAD);
}

void SetPalette()
{
	int32_t i;

	if (GUI.grayscale)
	{
		uint16_t Brightness = IPPU.MaxBrightness;

		for (i = 0; i < 256; i++)
		{
			GUI.colors[i].flags = DoRed | DoGreen | DoBlue;
			GUI.colors[i].red = GUI.colors[i].green = GUI.colors[i].blue = (uint16_t) (((((PPU.CGDATA[i] >> 0) & 0x1F) * Brightness * 50) + (((PPU.CGDATA[i] >> 5) & 0x1F) * Brightness * 69) + (((PPU.CGDATA[i] >> 10) & 0x1F) * Brightness * 21)) * 1.40935);
		}

		XStoreColors(GUI.display, GUI.cmap, GUI.colors, 256);
	}
	else if (GUI.pseudo)
	{
		for (i = 0; i < 256; i++)
		{
			GUI.colors[i].flags = DoRed | DoGreen | DoBlue;
			GUI.colors[i].red   = GUI.fixed_colours[i].red << 11;
			GUI.colors[i].green = GUI.fixed_colours[i].green << 11;
			GUI.colors[i].blue  = GUI.fixed_colours[i].blue << 11;
		}

		XStoreColors(GUI.display, GUI.cmap, GUI.colors, 256);
	}
}

void Scale16(int32_t width, int32_t height)
{
	uint32_t x_error;
	uint32_t y_error = 0;
	int32_t  yy = height - 1;
	uint32_t x_fraction = (width * 0x10000) / GUI.window_width;
	uint32_t y_fraction = (height * 0x10000) / GUI.window_height;

	for (int32_t y = GUI.window_height - 1; y >= 0; y--)
	{
		uint16_t* d = (uint16_t*) (GUI.image_date + y * GUI.bytes_per_line) + GUI.window_width - 1;
		uint16_t* s = (uint16_t*) (GUI.output_screen + yy * GUI.output_pitch) + width - 1;
		y_error += y_fraction;

		while (y_error >= 0x10000)
		{
			yy--;
			y_error -= 0x10000;
		}

		x_error = 0;

		for (int32_t x = GUI.window_width - 1; x >= 0; x--)
		{
			*d-- = *s;
			x_error += x_fraction;

			while (x_error >= 0x10000)
			{
				s--;
				x_error -= 0x10000;
			}
		}
	}
}

void Convert16To24(int32_t width, int32_t height)
{
	if (!GUI.image_needs_scaling)
	{
		// Convert
		for (int32_t y = 0; y < height; y++)
		{
			uint32_t* d = (uint32_t*) (GUI.image_date + y * GUI.bytes_per_line);
			uint16_t* s = (uint16_t*) (GUI.output_screen + y * GUI.output_pitch);

			for (int32_t x = 0; x < width; x++)
			{
				uint32_t pixel = *s++;
				*d++ = (((pixel >> 11) & 0x1f) << (GUI.RedShift + 3)) | (((pixel >> 6) & 0x1f) << (GUI.GreenShift + 3)) | ((pixel & 0x1f) << (GUI.BlueShift + 3));
			}
		}

		return;
	}

	// Scale and convert
	uint32_t x_error;
	uint32_t x_fraction;
	uint32_t y_error = 0;
	uint32_t y_fraction;
	int32_t    yy = 0;
	x_fraction = (width * 0x10000) / GUI.window_width;
	y_fraction = (height * 0x10000) / GUI.window_height;

	for (int32_t y = 0; y < GUI.window_height; y++)
	{
		uint32_t* d = (uint32_t*) (GUI.image_date + y * GUI.bytes_per_line);
		uint16_t* s = (uint16_t*) (GUI.output_screen + yy * GUI.output_pitch);
		y_error += y_fraction;

		while (y_error >= 0x10000)
		{
			yy++;
			y_error -= 0x10000;
		}

		x_error = 0;

		for (int32_t x = 0; x < GUI.window_width; x++)
		{
			uint32_t pixel = *s;
			*d++ = (((pixel >> 11) & 0x1f) << (GUI.RedShift + 3)) | (((pixel >> 6) & 0x1f) << (GUI.GreenShift + 3)) | ((pixel & 0x1f) << (GUI.BlueShift + 3));
			x_error += x_fraction;

			while (x_error >= 0x10000)
			{
				s++;
				x_error -= 0x10000;
			}
		}
	}
}

void Convert16To24Packed(int32_t width, int32_t height)
{
	if (!GUI.image_needs_scaling)
	{
		// Convert
		for (int32_t y = 0; y < height; y++)
		{
			uint8_t*  d = (uint8_t*) (GUI.image_date + y * GUI.bytes_per_line);
			uint16_t* s = (uint16_t*) (GUI.output_screen + y * GUI.output_pitch);

			if (GUI.RedShift < GUI.BlueShift)
			{
				// Order is RGB
				for (int32_t x = 0; x < width; x++)
				{
					uint32_t pixel = *s++;
					*d++         = (pixel >> (11 - 3)) & 0xf8;
					*d++         = (pixel >> (6 - 3)) & 0xf8;
					*d++         = (pixel & 0x1f) << 3;
				}
			}
			else
			{
				// Order is BGR
				for (int32_t x = 0; x < width; x++)
				{
					uint32_t pixel = *s++;
					*d++         = (pixel & 0x1f) << 3;
					*d++         = (pixel >> (6 - 3)) & 0xf8;
					*d++         = (pixel >> (11 - 3)) & 0xf8;
				}
			}
		}

		return;
	}

	// Scale and convert
	uint32_t x_error;
	uint32_t y_error = 0;
	int32_t yy = 0;
	uint32_t x_fraction = (width * 0x10000) / GUI.window_width;
	uint32_t y_fraction = (height * 0x10000) / GUI.window_height;

	for (int32_t y = 0; y < GUI.window_height; y++)
	{
		uint8_t*  d = (uint8_t*) (GUI.image_date + y * GUI.bytes_per_line);
		uint16_t* s = (uint16_t*) (GUI.output_screen + yy * GUI.output_pitch);
		y_error += y_fraction;
		x_error = 0;

		while (y_error >= 0x10000)
		{
			yy++;
			y_error -= 0x10000;
		}

		if (GUI.RedShift < GUI.BlueShift)
		{
			// Order is RGB
			for (int32_t x = 0; x < GUI.window_width; x++)
			{
				uint32_t pixel = *s;
				*d++ = (pixel >> (11 - 3)) & 0xf8;
				*d++ = (pixel >> (6 - 3)) & 0xf8;
				*d++ = (pixel & 0x1f) << 3;
				x_error += x_fraction;

				while (x_error >= 0x10000)
				{
					s++;
					x_error -= 0x10000;
				}
			}
		}
		else
		{
			// Order is BGR
			for (int32_t x = 0; x < GUI.window_width; x++)
			{
				uint32_t pixel = *s;
				*d++ = (pixel & 0x1f) << 3;
				*d++ = (pixel >> (6 - 3)) & 0xf8;
				*d++ = (pixel >> (11 - 3)) & 0xf8;
				x_error += x_fraction;

				while (x_error >= 0x10000)
				{
					s++;
					x_error -= 0x10000;
				}
			}
		}
	}
}

void Convert16To8(int32_t width, int32_t height)
{
	if (!GUI.image_needs_scaling)
	{
		// Convert
		for (int32_t y = 0; y < height; y++)
		{
			uint8_t*  d = (uint8_t*) GUI.image_date + y * GUI.bytes_per_line;
			uint16_t* s = (uint16_t*) (GUI.output_screen + y * GUI.output_pitch);

			for (int32_t x = 0; x < width; x++)
				*d++ = GUI.palette[*s++];
		}

		return;
	}

	// Scale and convert
	uint32_t x_error;
	uint32_t y_error = 0;
	int32_t  yy = 0;
	uint32_t x_fraction = (width * 0x10000) / GUI.window_width;
	uint32_t y_fraction = (height * 0x10000) / GUI.window_height;

	for (int32_t y = 0; y < GUI.window_height; y++)
	{
		uint8_t*  d = (uint8_t*) GUI.image_date + y * GUI.bytes_per_line;
		uint16_t* s = (uint16_t*) (GUI.output_screen + yy * GUI.output_pitch);
		y_error += y_fraction;
		x_error = 0;

		while (y_error >= 0x10000)
		{
			yy++;
			y_error -= 0x10000;
		}

		for (int32_t x = 0; x < GUI.window_width; x++)
		{
			*d++ = GUI.palette[*s];
			x_error += x_fraction;

			while (x_error >= 0x10000)
			{
				s++;
				x_error -= 0x10000;
			}
		}
	}
}

void TextMode()
{
	XAutoRepeatOn(GUI.display);
}
