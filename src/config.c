#include "../include/config.h"


//	
//	Global Variables
//	

ConfigValues g_config = {
	.theme = THEME_DEFAULT,
	.clr_background = { 0x00, 0x00, 0x00, 0xFF },
};

static bool __is_settings_open = false;


//	
//	Function Definitions
//	

int LoadSettings(const char *filename) {
	if (filename == NULL) return 1;

	FILE *f = fopen(filename, "rb");
	if (f == NULL) return 2;

	int len = fread(&g_config, sizeof(ConfigValues), 1, f);
	if (len != 1) return 3;

	// Load style from file
	ConfigLoadTheme(g_config.theme, true);

	fclose(f);
	return 0;
}

int SaveSettings(const char *filename) {
	if (filename == NULL) return 1;

	FILE *f = fopen(filename, "wb");
	if (f == NULL) return 2;

	int len = fwrite(&g_config, sizeof(ConfigValues), 1, f);
	if (len != 1) return 3;

	fclose(f);
	return 0;
}

void SettingsWindow() {
	if (!__is_settings_open) return;
	GuiUnlock();

	// Define Settings window boundary
	Rectangle rec_window = {
		SETTINGS_WINDOW_PADDING, SETTINGS_WINDOW_PADDING,
		GetRenderWidth() - SETTINGS_WINDOW_PADDING * 2.0f,
		GetRenderHeight() - SETTINGS_WINDOW_PADDING * 2.0f,
	};

	// Draw window box
	bool should_close = GuiWindowBox(rec_window, "Settings");
	if (should_close) {
		CloseSettings();
		return;
	}

	// Background Colour
	Rectangle rec_clr_bg = {
		rec_window.x + 20,
		rec_window.y + 60,
		200, 200,
	};
	GuiLabel((Rectangle){ rec_clr_bg.x, rec_clr_bg.y - 20, 200, 20 }, "Background Colour");
	GuiColorPicker(rec_clr_bg, "Background Colour", &g_config.clr_background);

	// Graph Colour
	Rectangle rec_clr_graph = {
		rec_clr_bg.x,
		rec_clr_bg.y + rec_clr_bg.height + 40,
		200, 200,
	};
	GuiLabel((Rectangle){ rec_clr_graph.x, rec_clr_graph.y - 20, 200, 20 }, "Interface Theme");
	int theme;
	switch (g_config.theme) {
		case THEME_DEFAULT: theme = 0; break;
		case THEME_DARK: theme = 1; break;
	}
	GuiListView(rec_clr_graph, "Light;Dark", NULL, &theme);
	Theme new_theme;
	switch (theme) {
		default:
		case 0: new_theme = THEME_DEFAULT; break;
		case 1: new_theme = THEME_DARK; break;
	}
	ConfigLoadTheme(new_theme, false);

	// Save & Load buttons
	Rectangle rec_save = {
		rec_window.x + 20,
		rec_window.y + rec_window.height - 20 - 40,
		150, 40,
	};
	if (GuiButton(rec_save, "Save Settings")) SaveSettings(SETTINGS_FILE_NAME);

	Rectangle rec_load = {
		rec_save.x + rec_save.width + 20,
		rec_save.y,
		150, 40,
	};
	if (GuiButton(rec_load, "Load Settings")) LoadSettings(SETTINGS_FILE_NAME);

	GuiLock();
}

void ConfigLoadTheme(Theme theme, bool force_reload) {
	if (!force_reload && g_config.theme == theme) return;
	g_config.theme = theme;

	switch (theme) {
		case THEME_DEFAULT: GuiLoadStyleDefault(); break;
		case THEME_DARK: GuiLoadStyle(SETTINGS_RESOURCE_PATH "/style_dark.rgs"); break;
	}
}

void OpenSettings() {
	__is_settings_open = true;
}

void CloseSettings() {
	__is_settings_open = false;
}

bool IsSettingsOpen() {
	return __is_settings_open;
}
