#include "../include/input_manager.hpp"
#include "../backend/sdl3_input_manager.hpp"
#include <memory>

namespace btd::io {
	std::unique_ptr<InputManager> createInputManager() {
		return std::make_unique<SDL3InputManager>();
	}
};
