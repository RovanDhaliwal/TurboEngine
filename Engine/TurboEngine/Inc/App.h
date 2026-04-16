#pragma once


namespace TurboEngine
{
	struct AppConfig
	{
		std::wstring appName = L"AppNAme";
		uint32_t winWidth = 1200;
		uint32_t winHeight = 800;
		bool FullScreen = false;

	};

	class App final
	{
	public:
		void Run(const AppConfig& config);
		void Quit();

	private:
		bool mRunning = false;
	};
}