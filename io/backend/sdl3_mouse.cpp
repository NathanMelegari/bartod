#include "sdl3_mouse.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_scancode.h>
#include <cstddef>
#include <cstdint>

namespace btd::io {
	int SDL3Mouse::indexSDLButton(uint8_t b) const noexcept {
		switch(b) {
			case SDL_BUTTON_LEFT: return 0;
			case SDL_BUTTON_RIGHT: return 1;
			case SDL_BUTTON_MIDDLE: return 2;
			default: return -1;
		}
	}

	int SDL3Mouse::indexMouseButton(MouseButton btn) const noexcept {

		switch(btn) {
			case MouseButton::Left: return 0;
			case MouseButton::Right: return 1;
			case MouseButton::Middle: return 2;
			default: return -1;
		}
	}

	glm::vec2 SDL3Mouse::position() const noexcept {
		float x = 0.0f;
		float y = 0.0f;

		SDL_GetMouseState(&x, &y);

		return {x, y};
	}

	void SDL3Mouse::beginFrame() noexcept {
		previous_ = current_;
		pressed_.fill(false);
		released_.fill(false);
	}

	void SDL3Mouse::processEvent(const SDL_Event *event) noexcept {
		if(!event) return;

		switch(event->type) {
			case SDL_EVENT_MOUSE_BUTTON_DOWN: {
				const int idx = indexSDLButton(event->button.button);
				if(idx >= 0) {
					current_[idx] = true;
					pressed_[idx] = true;
				}
				break;
			}
			case SDL_EVENT_MOUSE_BUTTON_UP: {
				const int idx = indexSDLButton(event->button.button);
				if(idx >= 0) {
					current_[idx] = false;
					released_[idx] = true;
				}
				break;
			}
		}
	}

	bool SDL3Mouse::isButtonPressed(MouseButton btn) const noexcept {
		const int idx = indexMouseButton(btn);
		return idx >= 0 && pressed_[idx];
	}

	bool SDL3Mouse::isButtonDown(MouseButton btn) const noexcept {
		const int idx = indexMouseButton(btn);
		return idx >= 0 && current_[idx];
	}

	bool SDL3Mouse::isButtonReleased(MouseButton btn) const noexcept {
		const int idx = indexMouseButton(btn);
		return idx >= 0 && released_[idx];
	}
};
