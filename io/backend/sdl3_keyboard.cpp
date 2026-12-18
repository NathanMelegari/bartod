#include "sdl3_keyboard.hpp"
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_scancode.h>
#include <cstddef>

namespace btd::io {
	SDL_Scancode SDL3Keyboard::toSDLScancode(Key key) const noexcept {

		switch(key) {
			case Key::W: return SDL_SCANCODE_W;
			case Key::S: return SDL_SCANCODE_S;
			case Key::A: return SDL_SCANCODE_A;
			case Key::D: return SDL_SCANCODE_D;
			case Key::SPACE: return SDL_SCANCODE_SPACE;
			default: return SDL_SCANCODE_UNKNOWN;
		}
	}

	void SDL3Keyboard::beginFrame() noexcept {
		previous_ = current_;
		pressed_.fill(false);
		released_.fill(false);
	}

	void SDL3Keyboard::processEvent(const SDL_Event *event) noexcept {
		if(!event) return;

		switch(event->type) {
			case SDL_EVENT_KEY_DOWN: {
				const SDL_Scancode scancode = event->key.scancode;

				if(scancode > SDL_SCANCODE_UNKNOWN &&
						scancode < SDL_SCANCODE_COUNT) {
					current_[scancode] = true;
					if(!event->key.repeat) pressed_[scancode] = true;
				}

				break;
			}
			case SDL_EVENT_KEY_UP: {
				const SDL_Scancode scancode = event->key.scancode;

				if(scancode > SDL_SCANCODE_UNKNOWN &&
						scancode < SDL_SCANCODE_COUNT) {
					current_[scancode] = false;
					released_[scancode] = true;
				}

				break;
			}
		}
	}

	bool SDL3Keyboard::isKeyPressed(Key key) const noexcept {
		const auto scancode = toSDLScancode(key);
		return scancode != SDL_SCANCODE_UNKNOWN && pressed_[scancode];
	}

	bool SDL3Keyboard::isKeyDown(Key key) const noexcept {
		const auto scancode = toSDLScancode(key);
		return scancode != SDL_SCANCODE_UNKNOWN && current_[scancode];
	}

	bool SDL3Keyboard::isKeyReleased(Key key) const noexcept {
		const auto scancode = toSDLScancode(key);
		return scancode != SDL_SCANCODE_UNKNOWN && released_[scancode];
	}
};
