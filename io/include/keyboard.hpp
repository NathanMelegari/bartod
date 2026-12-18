#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>

namespace btd::io {
	enum class Key {
		W, S, A, D,
		SPACE
	};

	class Keyboard {
		public:
			virtual ~Keyboard() = default;
			virtual void beginFrame() noexcept = 0;
			virtual void processEvent(const SDL_Event *event) noexcept = 0;
			virtual bool isKeyPressed(Key key) const noexcept = 0;
			virtual bool isKeyDown(Key key) const noexcept = 0;
			virtual bool isKeyReleased(Key key) const noexcept = 0;
	};
};
