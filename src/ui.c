#include "../include/ui.h"


//	
//	Global Variable Definitions
//


//	
//	Function Definitions
//

bool UI_HandleInputs() {
	if (IsKeyPressed(KEY_F)) ToggleFullscreen();
	if (IsKeyPressed(KEY_ESCAPE)) {
		if (IsSettingsOpen()) {
			CloseSettings();
		} else {
			// TODO: Add confirmation menu before quitting
			return true;
		}
	}

	return false;
}
