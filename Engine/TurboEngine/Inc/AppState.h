#pragma once


namespace TurboEngine
{
	class AppState
	{
	public:
		virtual ~AppState() = default;
		virtual void Intiailize() {}
		virtual void Terminate() {}
		virtual void Update(float deltaTime) {}
		virtual void Render() {}
		virtual void DebugUI() {}
	};
}