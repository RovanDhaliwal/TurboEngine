#include <TurboEngine/Inc/TurboEngine.h>
#include "ShapeStates.h"

int WINAPI WinMain(HINSTANCE Instance, HINSTANCE, LPSTR, int)
{
	TurboEngine::AppConfig config;
	config.appName = L"Hello Mesh Builder";

	TurboEngine::App& myApp = TurboEngine::MainApp();
	myApp.AddState<ShapeStates>("ShapeState");
	myApp.Run(config);
	return 0;

}