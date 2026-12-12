#include "libretro_options.h"

#include "new/config.h"
#include "new/input.h"

#include "fxinst.h"
#include "gfx.h"

/* Compact option storage types. libretro's types are too bloated! */

typedef struct retro_core_option_value CoreOptionsValue;

typedef struct
{
	const char* key;
	const char* desc;
	const char* info;
	const char* categoryKey;
	const char* defaultValue;
	const CoreOptionsValue* values;
	size_t valuesSize;
} CompactOptionDefinition;

/* Submenu/Category Definitions */

static const struct retro_core_option_v2_category categories[] =
{{ "hacks",     "Emulation Hacks",       "Configure processor overclocking and emulation accuracy parameters." },
 { "gun_scope", "Super Scope Crosshair", "Configure crosshair styling and coloring for the Super Scope." },
 { "gun_just1", "Justifier 1 Crosshair", "Configure crosshair styling and coloring for the primary Justifier." },
 { "gun_just2", "Justifier 2 Crosshair", "Configure crosshair styling and coloring for the secondary Justifier." },
 { "gun_macsr", "MACS Rifle Crosshair",  "Configure crosshair styling and coloring for the MACS Rifle." },
 { NULL, NULL, NULL }};

/* Core Option Definitions */

static const CoreOptionsValue frameskipValues[] =
{{ "A",  "Disabled" },
 { "B",  "Auto" },
 { "C",  "Manual" }};

static const CompactOptionDefinition frameskipOption =
{"chisnes2_frameskip",
 "Frameskip",
 "Skip frames to avoid audio buffer under-run (crackling). May improve performance at the expense of visual smoothness. 'Auto' skips frames when advised by the frontend. 'Manual' utilises the 'Frameskip Threshold (%)' setting.",
 NULL,
 "A",
 frameskipValues,
 sizeof(frameskipValues)};

static const CoreOptionsValue frameskipThresholdValues[] =
{{ "A",  "15%" },
 { "B",  "18%" },
 { "C",  "21%" },
 { "D",  "24%" },
 { "E",  "27%" },
 { "F",  "30%" },
 { "G",  "33%" },
 { "H",  "36%" },
 { "I",  "39%" },
 { "J",  "42%" },
 { "K",  "45%" },
 { "L",  "48%" },
 { "M",  "51%" },
 { "N",  "54%" },
 { "O",  "57%" },
 { "P",  "60%" }};

static const uint8_t frameskipThresholds[] =
{ 15, 18, 21, 24, 27, 30, 33, 36, 39, 42, 45, 48, 51, 54, 57, 60 };

static const CompactOptionDefinition frameskipThresholdOption =
{"chisnes2_frameskip_threshold",
 "Frameskip Threshold (%)",
 "When 'Frameskip' is set to 'Manual', specifies the audio buffer occupancy threshold (percentage) below which frames will be skipped. Higher values reduce the risk of crackling by causing frames to be dropped more frequently.",
 NULL,
 "G",
 frameskipThresholdValues,
 sizeof(frameskipThresholdValues)};

static const CoreOptionsValue bsxBIOSValues[] =
{{ "A",  "Skip" },
 { "B",  "Load (if available)" }};

static const CompactOptionDefinition bsxBIOSOption =
{"chisnes2_bsx_bios",
 "Load the BSX BIOS",
 "Many BSX games can run without the BSX BIOS. By disabling it the emulator will boot directly into the game.",
 NULL,
 "A",
 bsxBIOSValues,
 sizeof(bsxBIOSValues)};

static const CoreOptionsValue fxOverclockValues[] =
{{ "A",  "5 MHz (Faster - Heavy Underclock)" },
 { "B",  "6 MHz (Faster - Underclock)" },
 { "C",  "7 MHz (Faster - Underclock)" },
 { "D",  "8 MHz (Faster - Light Underclock)" },
 { "E",  "9 MHz (Faster - Light Underclock)" },
 { "F",  "10 MHz (SNES Default)" },
 { "G",  "11 MHz (Smoother - Light Overclock)" },
 { "H",  "12 MHz (Smoother - Light Overclock)" },
 { "I",  "13 MHz (Smoother - Overclock)" },
 { "J",  "14 MHz (Smoother - Overclock)" },
 { "K",  "15 MHz (Smoother - Overclock)" },
 { "L",  "20 MHz (Smoother - Heavy Overclock)" },
 { "M",  "30 MHz (Smoother - Heavy Overclock)" },
 { "N",  "40 MHz (Smoother - Max Overclock)" }};

static const uint8_t fxClockCycles[] =
{ 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 20, 30, 40 };

static const CompactOptionDefinition fxOverclockOption =
{"chisnes2_overclock_superfx",
 "SuperFX Overclock",
 "Adjust the SuperFX chip clock. 'Faster' (underclock) lowers CPU load to improve emulation speed and audio on handhelds like the PS Vita. 'Smoother' (overclock) boosts internal 3D game framerates on fast devices.",
 "hacks",
 "F",
 fxOverclockValues,
 sizeof(fxOverclockValues)};

static const CoreOptionsValue reduceFlickerValues[] =
{{ "A", "Disabled" },
 { "B", "Enabled" }};

static const CompactOptionDefinition reduceFlickerOption =
{"chisnes2_reduce_sprite_flicker",
 "Reduce Flickering (can break some games)",
 "Increases number of sprites that can be drawn simultaneously on screen. Reduces flickering in games.",
 "hacks",
 "A",
 reduceFlickerValues,
 sizeof(reduceFlickerValues)};

static const CoreOptionsValue sharedCrosshairStyles[] =
{{ "A", "None" },
 { "B", "Small Dot" },
 { "C", "Small Cross" },
 { "D", "Big Cross" },
 { "E", "Small X" },
 { "F", "Big X" },
 { "G", "Small Combo" },
 { "H", "Big Combo" },
 { "I", "Diamond Cross" },
 { "J", "Circle Cross" },
 { "K", "Square Cross" },
 { "L", "Interrupted Cross" },
 { "M", "Interrupted X" },
 { "N", "Interrupted Combo" },
 { "O", "Interrupted Square with Cross" },
 { "P", "Cross Outline" },
 { "Q", "Big Cross with Square" }};

static const CoreOptionsValue sharedColors[] =
{{ "A", "Transparent" },
 { "B", "Black" },
 { "C", "Dark Gray" },
 { "D", "Gray" },
 { "E", "Light Gray" },
 { "F", "White" },
 { "G", "Red" },
 { "H", "Orange" },
 { "I", "Yellow" },
 { "J", "Green" },
 { "K", "Cyan" },
 { "L", "Sky" },
 { "M", "Blue" },
 { "N", "Violet" },
 { "O", "Magenta" },
 { "P", "Purple" }};

static const CompactOptionDefinition gunScopeStyleOption =
{"chisnes2_gun_scope_style",
 "Crosshair Style",
 "Select the crosshair shape for the Super Scope.",
 "gun_scope",
 "J",
 sharedCrosshairStyles,
 sizeof(sharedCrosshairStyles)
};

static const CompactOptionDefinition gunScopeColor1Option =
{"chisnes2_gun_scope_color1",
 "Primary Color",
 "Select the primary crosshair color for the Super Scope.",
 "gun_scope",
 "G",
 sharedColors,
 sizeof(sharedColors)};

static const CompactOptionDefinition gunScopeColor2Option =
{"chisnes2_gun_scope_color2",
 "Secondary Color",
 "Select the secondary crosshair color for the Super Scope.",
 "gun_scope",
 "H",
 sharedColors,
 sizeof(sharedColors)};

static const CompactOptionDefinition gunJust1StyleOption =
{"chisnes2_gun_just1_style",
 "Crosshair Style",
 "Select the crosshair shape for the first Justifier.",
 "gun_just1",
 "L",
 sharedCrosshairStyles,
 sizeof(sharedCrosshairStyles)};

static const CompactOptionDefinition gunJust1Color1Option =
{"chisnes2_gun_just1_color1",
 "Primary Color",
 "Select the primary crosshair color for the first Justifier.",
 "gun_just1",
 "K",
 sharedColors,
 sizeof(sharedColors)};

static const CompactOptionDefinition gunJust1Color2Option =
{"chisnes2_gun_just1_color2",
 "Secondary Color",
 "Select the secondary crosshair color for the first Justifier.",
 "gun_just1",
 "M",
 sharedColors,
 sizeof(sharedColors)};

static const CompactOptionDefinition gunJust2StyleOption =
{"chisnes2_gun_just2_style",
 "Crosshair Style",
 "Select the crosshair shape for the second Justifier lightgun.",
 "gun_just2",
 "M",
 sharedCrosshairStyles,
 sizeof(sharedCrosshairStyles)
};

static const CompactOptionDefinition gunJust2Color1Option =
{"chisnes2_gun_just2_color1",
 "Primary Color",
 "Select the primary crosshair color for the second Justifier.",
 "gun_just2",
 "O",
 sharedColors,
 sizeof(sharedColors)};

static const CompactOptionDefinition gunJust2Color2Option =
{"chisnes2_gun_just2_color2",
 "Secondary Color",
 "Select the secondary crosshair color for the second Justifier.",
 "gun_just2",
 "P",
 sharedColors,
 sizeof(sharedColors)};

static const CompactOptionDefinition gunMACSStyleOption =
{"chisnes2_gun_macsr_style",
 "Crosshair Style",
 "Select the crosshair shape for the MACS Rifle.",
 "gun_macsr",
 "Q",
 sharedCrosshairStyles,
 sizeof(sharedCrosshairStyles)};

static const CompactOptionDefinition gunMACSColor1Option =
{"chisnes2_gun_macsr_color1",
 "Primary Color",
 "Select the primary crosshair color for the MACS Rifle.",
 "gun_macsr",
 "J",
 sharedColors,
 sizeof(sharedColors)};

static const CompactOptionDefinition gunMACSColor2Option =
{"chisnes2_gun_macsr_color2",
 "Secondary Color",
 "Select the secondary crosshair color for the MACS Rifle.",
 "gun_macsr",
 "C",
 sharedColors,
 sizeof(sharedColors)};

static const CompactOptionDefinition* options[] =
{&frameskipOption,
 &frameskipThresholdOption,
 &bsxBIOSOption,
 &fxOverclockOption,
 &reduceFlickerOption,
 &gunScopeStyleOption,
 &gunScopeColor1Option,
 &gunScopeColor2Option,
 &gunJust1StyleOption,
 &gunJust1Color1Option,
 &gunJust1Color2Option,
 &gunJust2StyleOption,
 &gunJust2Color1Option,
 &gunJust2Color2Option,
 &gunMACSStyleOption,
 &gunMACSColor1Option,
 &gunMACSColor2Option};

void SetCoreOptions(void)
{
	size_t num_options = sizeof(options) / sizeof(options[0]);
	struct retro_core_options_v2 optionGroups;
	struct retro_core_option_v2_definition* expandedOpts = calloc(num_options + 1, sizeof(struct retro_core_option_v2_definition));

	if (!expandedOpts)
		return;

	for (size_t i = 0; i < num_options; i++)
	{
		expandedOpts[i].key           = options[i]->key;
		expandedOpts[i].desc          = options[i]->desc;
		expandedOpts[i].info          = options[i]->info;
		expandedOpts[i].category_key  = options[i]->categoryKey;
		expandedOpts[i].default_value = options[i]->defaultValue;
		memmove(expandedOpts[i].values, options[i]->values, options[i]->valuesSize);
	}

	optionGroups.categories = (struct retro_core_option_v2_category*) categories;
	optionGroups.definitions = expandedOpts;
	EnvironmentCall(RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2, (void*) &optionGroups);
	free(expandedOpts);
}

static inline void GetVar(retro_environment_t EnvironmentCall, struct retro_variable* var, const char* defaultVal)
{
	if (!EnvironmentCall(RETRO_ENVIRONMENT_GET_VARIABLE, var) || !var->value)
		var->value = defaultVal;
}

static inline uint8_t OptionToArrayIndex(const char* option)
{
	return *option - 'A';
}

static uint8_t prevFrameskipType = FRAMESKIP_DISABLED;

void UpdateCoreOptions(bool firstRun)
{
	struct retro_variable var;
	uint8_t tmp;

	/* 1. Frameskip */
	var.key = frameskipOption.key;
	GetVar(EnvironmentCall, &var, frameskipOption.defaultValue);
	uint8_t frameskipType = OptionToArrayIndex(var.value);

	/* 2. Frameskip Threshold */
	var.key = frameskipThresholdOption.key;
	GetVar(EnvironmentCall, &var, frameskipThresholdOption.defaultValue);
	uint8_t frameskipThreshold = frameskipThresholds[OptionToArrayIndex(var.value)];

	/* 3. BSX BIOS */
	var.key = bsxBIOSOption.key;
	GetVar(EnvironmentCall, &var, bsxBIOSOption.defaultValue);
	Settings.LoadBSXBIOS = (bool) OptionToArrayIndex(var.value);

	/* 4. FX Overclock */
	var.key = fxOverclockOption.key;
	GetVar(EnvironmentCall, &var, fxOverclockOption.defaultValue);
	tmp = fxClockCycles[OptionToArrayIndex(var.value)];
	FX.SpeedPerLine = (uint32_t) ((582340.5f * (float) tmp) * ((1.f / (Settings.PAL ? 50.f : 60.f)) / ((float) Timings.VMax)));

	/* 5. Sprite Flicker */
	var.key = reduceFlickerOption.key;
	GetVar(EnvironmentCall, &var, reduceFlickerOption.defaultValue);
	GFX.ReducedSpriteFlicker = (bool) OptionToArrayIndex(var.value);

	/* 6. Guns */
	static const CompactOptionDefinition* gunOption[4][3] =
	{{ &gunScopeStyleOption, &gunScopeColor1Option, &gunScopeColor2Option },
	 { &gunJust1StyleOption, &gunJust1Color1Option, &gunJust1Color2Option },
	 { &gunJust2StyleOption, &gunJust2Color1Option, &gunJust2Color2Option },
	 { &gunMACSStyleOption,  &gunMACSColor1Option,  &gunMACSColor2Option }};

	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			var.key = gunOption[i][j]->key;
			GetVar(EnvironmentCall, &var, gunOption[i][j]->defaultValue);
			tmp = OptionToArrayIndex(var.value);

			switch (j)
			{
				case 0:
					ControlState.crosshairs[i].index   = tmp;
					break;
				case 1:
					ControlState.crosshairs[i].fgColor = tmp;
					break;
				case 2:
					ControlState.crosshairs[i].bgColor = tmp;
					break;
			}
		}
	}

	SetFrameskipConfig(frameskipType, frameskipThreshold);

	if (!firstRun && frameskipType != prevFrameskipType)
		SetAudioBuffStatusCallback();

	prevFrameskipType = frameskipType;
}
