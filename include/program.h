#pragma once

#include <imgui.h>
#include <optional>

/**
 * @brief Class representing an instance of the program and encapsulating global
 *        state.
 */
class Program
{
	public:
	Program();
	Program(const Program&) = delete;
	Program(Program&&) = delete;
	~Program();

	void Run();

	auto operator=(const Program&) -> Program& = delete;
	auto operator=(Program&&) -> Program& = delete;

#ifdef __EMSCRIPTEN__
	friend void WebLoop(void* arg);
#endif // __EMSCRIPTEN__

	private:
	/** @brief The program's main logic loop */
	void Update();
	/** @brief The program's main graphics loop */
	void Draw() const;

	std::optional<ImGuiIO&> imguiIO;
};

#ifdef __EMSCRIPTEN__
void WebLoop(void* arg);
#endif // __EMSCRIPTEN__
