#include <TurboEngine/Inc/TurboEngine.h>

using namespace TurboEngine;
using namespace TurboEngine::Core;
using namespace TurboEngine::Input;

class MainState : public AppState
{
	void Initialize() override
	{
		LOG("MainState: Initialize");
		
	}
	void Update(float deltaTime) override
	{
		if (InputSystem::Get()->IsKeyPressed(KeyCode::G))
		{
			MainApp().ChangeState("GameState");
		}
	}
	void Terminate() override
	{
		LOG("MainState: Terminate");
	}
};

class GameState : public AppState
{
	void Initialize() override
	{
		LOG("GameState: Intailize");
		
	}
	void Update(float deltaTime) override
	{
		if (InputSystem::Get()->IsKeyPressed(KeyCode::M))
		{
			MainApp().ChangeState("MainState");
		}
	}
	void Terminate() override
	{
		LOG("GameState: Terminate");
	}
};

int WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int)
{
	AppConfig config;
	config.appName = L"Hello Window";

	App& mainApp = MainApp();
	mainApp.AddState<MainState>("MainState");
	mainApp.AddState<GameState>("GameState");
	mainApp.Run(config);
	return 0;
}