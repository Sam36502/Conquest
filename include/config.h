#ifndef CONFIG_H
#define CONFIG_H

//
//	Settings & Config Module
//

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>

#include <raylib.h>
#include "raygui.h"


//	
//	Macro Constants
//	

#define SETTINGS_WINDOW_PADDING		50.0f	// px
#define SETTINGS_FILE_NAME			"config.bin"
#define SETTINGS_RESOURCE_PATH		"res"				


//
//	Type Definitions
//	

typedef enum {
	THEME_DEFAULT,
	THEME_DARK,
} Theme;

typedef struct {
	Theme theme;
	Color clr_background;
} ConfigValues;


//	
//	Global Variables
//	

extern ConfigValues g_config;


//	
//	Function Declarations
//	

//	Load settings from a file
//	
int LoadSettings(const char *filename);

//	Write current settings values to a file
//	
int SaveSettings(const char *filename);

//	Load Theme
//
void ConfigLoadTheme(Theme theme, bool force_reload);

//	Draw the settings window
//	
void SettingsWindow();

//	Open the settings window
//	
void OpenSettings();

//	Close the settings window
//	
void CloseSettings();

//	Check whether the settings window is open
//	
bool IsSettingsOpen();


#endif
