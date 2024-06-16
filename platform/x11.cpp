extern "C"
{
#include "chisnes.h"
#include "memmap.h"
#include "ppu.h"
#include "gfx.h"
#include "display.h"
#include "apu.h"
#include "soundux.h"
#include "controls.h"
#include "controls2.h"
#include "x11.h"
#include "new/config.h"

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
extern uint16_t joypads[8];

enum
{
	SPECIAL_NONE,
	SPECIAL_FFWD,
	SPECIAL_PAUSE,
	SPECIAL_TOGGLE,
	SPECIAL_EXIT,
};

void Scale16(int32_t width, int32_t height);
void Convert16To8(int32_t width, int32_t height);
void Convert16To24(int32_t width, int32_t height);
void Convert16To24Packed(int32_t width, int32_t height);
void SetupImage();

const uint32_t safety = 32;
uint8_t* ScreenBufs[] = {NULL, NULL, NULL, NULL};
uint8_t Palette[0x10000];

void  DeinitDisplay()
{
	uint32_t i;
	TextMode();

	for (i = 0; i < sizeof(GUI.to_free) / sizeof(GUI.to_free[0]); i++)
	{
		if (GUI.to_free[i])
		{
			free(GUI.to_free[i]);
			GUI.to_free[i] = NULL;
		}
	}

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

static void SetSpeedPercentage(unsigned p)
{
	uint32_t normalSpeed = Settings.PAL ? Settings.FrameTimePAL : Settings.FrameTimeNTSC;
	FrameTime = normalSpeed * 100 / p;
}

void InitDisplay(int32_t, char**)
{
	GUI.FlipCounter   = 0;
	GUI.NumFlipFrames = 1;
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
	GUI.screen_num    = XScreenNumberOfScreen(GUI.screen);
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

	if ((GUI.ScreenDepth != 8 && GUI.ScreenDepth != 15 && GUI.ScreenDepth != 16 && GUI.ScreenDepth != 24) || (matches[0].c_class != PseudoColor && matches[0].c_class != TrueColor && matches[0].c_class != GrayScale))
		_exit(1);

	GUI.pseudo    = matches[0].c_class == PseudoColor || matches[0].c_class == GrayScale;
	GUI.grayscale = matches[0].c_class == GrayScale;

	if (GUI.ScreenDepth != 8 || !GUI.pseudo)
	{
		GUI.RedShift   = ffs(matches[0].red_mask) - 1;
		GUI.GreenShift = ffs(matches[0].green_mask) - 1;
		GUI.BlueShift  = ffs(matches[0].blue_mask) - 1;
		GUI.red_size   = matches[0].red_mask >> GUI.RedShift;
		GUI.green_size = matches[0].green_mask >> GUI.GreenShift;
		GUI.blue_size  = matches[0].blue_mask >> GUI.BlueShift;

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

	int* color_diff = new int[0x10000];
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

	delete[] color_diff;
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
	SetSpeedPercentage(100);

	switch (GUI.ScreenDepth)
	{
		case 8:
			GUI.bytes_per_pixel = 1;
			break;
		case 15:
		case 16:
			GUI.bytes_per_pixel = 2;
			break;
		case 24:
			if (GUI.image->bits_per_pixel == 24)
				GUI.bytes_per_pixel = 3;
			else
				GUI.bytes_per_pixel = 4;

			break;
		case 32:
			GUI.bytes_per_pixel = 4;
			break;
	}
}

void SetupImage()
{
	uint32_t i;
	int32_t image_width  = GUI.window_width;
	int32_t image_height = GUI.window_height;

	if (image_width < IMAGE_WIDTH)
		image_width = IMAGE_WIDTH;

	if (image_height < IMAGE_HEIGHT)
		image_height = IMAGE_HEIGHT;

	GUI.image_needs_scaling = true;

	for (i = 0; i < sizeof(GUI.to_free) / sizeof(GUI.to_free[0]); i++)
	{
		if (GUI.to_free[i])
		{
			free(GUI.to_free[i]);
			GUI.to_free[i] = NULL;
		}
	}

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

bool ReadMousePosition(int32_t which1, int& x, int& y, uint32_t& buttons)
{
	if (which1 != 0)
		return false;

	x = GUI.mouse_x;
	y = GUI.mouse_y;
	buttons = GUI.mouse_buttons;
	return true;
}

bool ReadSuperScopePosition(int& x, int& y, uint32_t& buttons)
{
	x = (int32_t) ((GUI.mouse_x - GUI.box.x) * (256.0 / (double) GUI.box.width));
	y = (int32_t) ((GUI.mouse_y - GUI.box.y) * (224.0 / (double) GUI.box.height));
	buttons = (GUI.mouse_buttons & 3) | (GUI.superscope_turbo << 2) | (GUI.superscope_pause << 3);
	return true;
}
} // extern "C"

#include <map>
using namespace std;

static class KeyboardSetup
{
public:
	static const char* GetKeySymName(int32_t sym)
	{
		static char Buf[64];
		sprintf(Buf, "'%c'(%d)", sym, sym);
		return Buf;
	}

	struct Keyfunction
	{
		uint32_t    param;
		bool        inited;
		int32_t     sym;
		const char* prefix;

	private:
		/* ensure nobody uses the assignment operator on us */
		void operator=(const Keyfunction& b);

	public:
		Keyfunction()
		: inited(false)
		{}

		Keyfunction(uint32_t p)
		: param(p)
		, inited(true)
		{}

		void Assign(const Keyfunction& b)
		{
			param  = b.param;
			inited = b.inited;
		}

		void SetName(int32_t s, const char* p)
		{
			sym    = s;
			prefix = p;
		}
	};

	struct Keydata
	{
		Keyfunction plain, shift, ctrl, alt;

	public:
		Keydata()
		{}

		void DefineAs(int32_t sym)
		{
			plain.SetName(sym, "");
			shift.SetName(sym, "shift+");
			ctrl.SetName(sym, "ctrl+");
			alt.SetName(sym, "alt+");
		}
	};

private:
	enum masktype
	{
		MaskNone,
		MaskCtrl,
		MaskShift,
		MaskAlt
	};

	map<int32_t, Keydata> keydata;

	void Define(int32_t sym, masktype mask, uint32_t param)
	{
		Keyfunction result(param);
		Keydata&    target = keydata[sym];
		target.DefineAs(sym);

		switch (mask)
		{
			case MaskCtrl:
				target.ctrl.Assign(result);
				break;
			case MaskShift:
				target.shift.Assign(result);
				break;
			case MaskAlt:
				target.alt.Assign(result);
				break;
			case MaskNone:
				target.plain.Assign(result);
				result.inited = false;

				/* so we'll not get warnings when overwriting
				 * these extra fields later: */
				if (!target.shift.inited)
					target.shift.Assign(result);

				if (!target.ctrl.inited)
					target.ctrl.Assign(result);

				if (!target.alt.inited)
					target.alt.Assign(result);

				break;
		}
	}

private:
	struct Key
	{
		int32_t  symbol;
		masktype mask;

	public:
		Key()
		: symbol(0)
		, mask(MaskNone)
		{}

		Key(int32_t sym)
		: symbol(sym)
		, mask(MaskNone)
		{}

		Key(int32_t sym, masktype m)
		: symbol(sym)
		, mask(m)
		{}
	};

	static Key Shift(int32_t symbol)
	{
		return Key(symbol, MaskShift);
	}

	static Key Ctrl(int32_t symbol)
	{
		return Key(symbol, MaskCtrl);
	}

	static Key Alt(int32_t symbol)
	{
		return Key(symbol, MaskAlt);
	}

private:
	void Define(uint32_t param, Key k1, Key k2 = Key(), Key k3 = Key(), Key k4 = Key())
	{
		if (k1.symbol)
			Define(k1.symbol, k1.mask, param);

		if (k2.symbol)
			Define(k2.symbol, k2.mask, param);

		if (k3.symbol)
			Define(k3.symbol, k3.mask, param);

		if (k4.symbol)
			Define(k4.symbol, k4.mask, param);
	}

public:
	/* Contruct the keyboard setup upon program start. */
	KeyboardSetup()
	{
		// player 1: tr,tl, x,a
		Define(0 | SNES_TR_MASK,     XK_z, XK_w, XK_b);
		Define(0 | SNES_TL_MASK,     XK_a, XK_q, XK_v);
		Define(0 | SNES_X_MASK,      XK_s, XK_e, XK_m);
		Define(0 | SNES_A_MASK,      XK_d, XK_t, XK_period);
		// player 1: right,left,down,up
		Define(0 | SNES_RIGHT_MASK,  XK_k, XK_Right);
		Define(0 | SNES_LEFT_MASK,   XK_h, XK_Left);
		Define(0 | SNES_DOWN_MASK,   XK_j, XK_Down);
		Define(0 | SNES_UP_MASK,     XK_u, XK_Up);
		// player 1: start,select, y,b
		Define(0 | SNES_START_MASK,  XK_Return);
		Define(0 | SNES_SELECT_MASK, XK_space);
		Define(0 | SNES_Y_MASK,      XK_x, XK_r);
		Define(0 | SNES_B_MASK,      XK_y, XK_c);
		// player 2: tr,tl, x,a
		Define(1 | SNES_TR_MASK,     XK_Delete);
		Define(1 | SNES_TL_MASK,     XK_Insert);
		Define(1 | SNES_X_MASK,      XK_Home);
		Define(1 | SNES_A_MASK,      XK_Prior);
		// player 2: right,left,down,up
		Define(1 | SNES_RIGHT_MASK,  XK_KP_4);
		Define(1 | SNES_LEFT_MASK,   XK_KP_6);
		Define(1 | SNES_DOWN_MASK,   XK_KP_2);
		Define(1 | SNES_UP_MASK,     XK_KP_8);
		// player 2: start,select,y,b
		Define(1 | SNES_START_MASK,  XK_KP_Enter);
		Define(1 | SNES_SELECT_MASK, XK_KP_Add);
		Define(1 | SNES_Y_MASK,      XK_End);
		Define(1 | SNES_B_MASK,      XK_Next);
		// specials
		Define(SPECIAL_FFWD,         XK_backslash);
		Define(SPECIAL_PAUSE,        XK_comma);
		Define(SPECIAL_TOGGLE,       XK_7);
		Define(SPECIAL_EXIT,         XK_Escape);
	}

public:
	const Keyfunction& GetKeyFunction(int32_t keycode, uint32_t keymask) const
	{
		static Keyfunction notfound;
		map<int32_t, Keydata>::const_iterator i = keydata.find(keycode);

		if (i != keydata.end())
		{
			// ShiftMask: shift ($0001)
			// LockMask:  capslock ($0002)
			// Mod1Mask:  alt ($0008)
			// Mod4Mask:  numlock ($0010)
			//         :  altgr ($2000)
			// Mod5Mask:  scrolllock ($0080)
			// Button1Mask: left mouse button ($0100)
			// Button2Mask: middle mouse button ($0200)
			// Button3Mask: right mouse button ($0400)

			if (keymask & (Mod1Mask | 0x2000))
				return i->second.alt;

			if (keymask & (ControlMask))
				return i->second.ctrl;

			if (keymask & (ShiftMask))
				return i->second.shift;

			return i->second.plain;
		}

		return notfound;
	}
}

KBSetup;

extern "C"
{
void ProcessEvents(bool block)
{
	while (block || XPending(GUI.display))
	{
		XEvent event;
		XNextEvent(GUI.display, &event);
		block = false;
		int32_t key = XKeycodeToKeysym(GUI.display, event.xkey.keycode, 0);
		const KeyboardSetup::Keyfunction& func = KBSetup.GetKeyFunction(key, event.xkey.state);
		const char* name[] = {"joy", "mouse", "scope", "m5", "just", "mswap", "m8", "just2", "macs"};

		switch (event.type)
		{
			case KeyPress:
				switch (func.param)
				{
					case SPECIAL_NONE:
						return;
					case SPECIAL_FFWD:
						SetSpeedPercentage(1500);
						return;
					case SPECIAL_PAUSE:
						Settings.Paused ^= 1;
						return;
					case SPECIAL_TOGGLE:
						++Settings.ControllerOption %= SNES_MAX_CONTROLLER_OPTIONS;
						printf("%s\n", name[Settings.ControllerOption]);
						ChangeInputDevice();
						return;
					case SPECIAL_EXIT:
						Exit();
						return;
				}

				/* fall through */
			case KeyRelease:
			{
				switch (func.param)
				{
					case SPECIAL_FFWD:
						SetSpeedPercentage(100);
						return;
					case SPECIAL_NONE:
					case SPECIAL_PAUSE:
					case SPECIAL_TOGGLE:
					case SPECIAL_EXIT:
						return;
				}

				uint8_t which = func.param &  7;
				uint16_t val  = func.param & ~7;
				SET_VALUE_OF_BITS(joypads[which], event.type == KeyPress, val);
				return;
			}
			case FocusOut:
				XAutoRepeatOn(GUI.display);
				/* fall through */
			case FocusIn:
				XFlush(GUI.display);
				break;
			case ConfigureNotify:
				if (event.xany.window != GUI.window || (GUI.window_width == event.xconfigure.width && GUI.window_height == event.xconfigure.height))
					return;

				GUI.window_width     = event.xconfigure.width;
				GUI.window_height    = event.xconfigure.height;
				IPPU.RenderThisFrame = true;
				SetupImage();
				return;
			case ClientMessage:
				if (event.xclient.message_type == XInternAtom(GUI.display, "WM_PROTOCOLS", True) && event.xclient.data.l[0] == XInternAtom(GUI.display, "WM_DELETE_WINDOW", True))
					Exit();

				return;
		}
	}
}

void PutImage(int32_t snes_width, int32_t snes_height)
{
	int32_t width   = snes_width;
	int32_t height  = snes_height;
	int32_t cheight = (height > SNES_HEIGHT_EXTENDED) ? SNES_HEIGHT_EXTENDED * 2 : SNES_HEIGHT_EXTENDED;
	GUI.output_screen = GFX.Screen;
	GUI.output_pitch  = GFX.Pitch;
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

	if ((GUI.ScreenDepth != 15 && GUI.ScreenDepth != 16) || (GUI.image_needs_scaling && GUI.interpolate != 5))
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
	GUI.last_snes_width  = snes_width;
	GUI.last_snes_height = snes_height;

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
} // extern "C"
