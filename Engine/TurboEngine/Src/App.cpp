#include "Precompiled.h"
#include "App.h"
#include "AppState.h"

using namespace TurboEngine;
using namespace TurboEngine::Core;
using namespace TurboEngine::Input;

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
	auto handle = myWindow.GetWindowHandle();
	InputSystem::StaticInitialize(handle);

	// after intializing singletons, intialize current state
	ASSERT(mCurrentState != nullptr, "App: need an app state to run");
	mCurrentState->Intiailize();

	InputSystem* input = InputSystem::Get();
	mRunning = true;

	// run app
	mRunning = true;

	while (mRunning)
	{
		myWindow.ProcessMessage();
		input->Update();
		if (!myWindow.IsActive() || input->IsKeyPressed(KeyCode::ESCAPE))
		{
			Quit();
			continue;
		}
		
		if (mNextState != nullptr)
		{
			mCurrentState->Terminate();
			mCurrentState = std::exchange(mNextState, nullptr);
			mCurrentState->Intiailize();
		}

		float deltaTime = TimeUtil::GetDeltaTime();
#if defined(_DEBUG)
		if (deltaTime > 0.5f)
		{
			LOG("App: really long deltatime, skipping frame %f", deltaTime);
			continue;
		}
#endif 
		mCurrentState->Update(deltaTime);

		//render floaw
	}
	// terminate active state first
	mCurrentState->Terminate();
	// for all system we build, shutdown all singletons
	
	// close app
	myWindow.Terminate();
	LOG("App Ended");
}
void App::Quit()
{
	mRunning = false;
}

void App::ChangeState(const std::string& stateName)
{
	auto iter = mAppStates.find(stateName);
	if (iter != mAppStates.end())
	{
		mNextState = iter->second.get();
	}

}