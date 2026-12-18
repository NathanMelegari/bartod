#include "sdl3_input_manager.hpp"
#include "sdl3_keyboard.hpp"
#include "sdl3_mouse.hpp"
#include <SDL3/SDL_events.h>
#include <memory>

namespace btd::io {

	SDL3InputManager::SDL3InputManager() {
		keyboard_ = std::make_unique<SDL3Keyboard>();
		mouse_ = std::make_unique<SDL3Mouse>();
	}

	Keyboard &SDL3InputManager::keyboard() noexcept {
		return *keyboard_;
	}

	Mouse &SDL3InputManager::mouse() noexcept {
		return *mouse_;
	}

	void SDL3InputManager::update() {
		keyboard_->beginFrame();
		mouse_->beginFrame();
	}
};
