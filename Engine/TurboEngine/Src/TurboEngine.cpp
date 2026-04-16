#include "Precompiled.h"
#include "TurboEngine.h"

TurboEngine::App& TurboEngine::MainApp()
{
	static App sApp;
	return sApp;
}