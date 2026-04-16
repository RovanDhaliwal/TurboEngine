#include "Precompiled.h"
#include "App.h"

using namespace TurboEngine;
using namespace TurboEngine::Core;

void App::Run(const AppConfig& config)
{
	// start the app
	LOG("App Started");

	// for all systems we build, intailize all singletons
	Window myWindow;
	myWindow.Initialize(
		GetModuleHandle(nullptr),
		config.appName,
		config.winWidth,
		config.winHeight);

	// run app
	mRunning = true;
	while (mRunning)
	{
		myWindow.ProcessMessage();
		if (!myWindow.IsActive())
		{
			Quit();
			continue;
		}
	}
	// for all system we build, shutdown all singletons
	// close app
	myWindow.Terminate();
	LOG("App Ended");
}
void App::Quit()
{
	mRunning = false;
}