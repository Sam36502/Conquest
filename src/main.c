//	
//		Conquest
//	
//	Simple Card Game
//	
//	(c) Samuel Pearce 2026
//	
//	Made with Raylib
//	

//	
//	Includes
//	

#include <raylib.h>
#include <raymath.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

#include "../include/config.h"
#include "../include/ui.h"

#define RAYGUI_IMPLEMENTATION
#include "../include/raygui.h"


//	
//	Macro Constants
//	

#define FRAMERATE 		60	// FPS


//	
//	Main Function
//	

int main(int argc, char *argv[]) {
	ChangeDirectory(GetApplicationDirectory());

	// Initialise Raylib
	SetTraceLogLevel(LOG_ALL);
	SetRandomSeed(time(NULL));
	InitWindow(1500, 1000,
		"Conquest"
	);
	SetWindowState(FLAG_WINDOW_RESIZABLE);
	SetTargetFPS(FRAMERATE);
	SetExitKey(-1);

	// Initialise EconSim modules
	LoadSettings(SETTINGS_FILE_NAME);

	// Main Loop
	bool window_should_close = false;
	while (!window_should_close) {
		window_should_close = UI_HandleInputs();

		// Start Drawing the frame
		BeginDrawing();
		ClearBackground(g_config.clr_background);

		// Lock background UI elements if the settings window is open
		if (IsSettingsOpen()) GuiLock();
		else GuiUnlock();

		if (GuiButton((Rectangle){ 10, 10, 100, 50 }, "Settings")) OpenSettings();

		SettingsWindow();

		DrawFPS(GetRenderWidth()/2.0f, 10);
		EndDrawing();
	}

	// Terminate
	CloseWindow();

	return EXIT_SUCCESS;
}

