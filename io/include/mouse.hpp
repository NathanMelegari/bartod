#pragma once

#include <SDL3/SDL_events.h>
#include <glm/glm.hpp>
#include <SDL3/SDL.h>

namespace btd::io {
	enum class MouseButton {
		Left,
		Right,
		Middle
	};

	class Mouse {
		public:
			virtual ~Mouse() = default;
			virtual glm::vec2 position() const noexcept = 0;
			virtual void beginFrame() noexcept = 0;
			virtual void processEvent(const SDL_Event *event) noexcept = 0;
			virtual bool isButtonPressed(MouseButton btn) const noexcept= 0;
			virtual bool isButtonDown(MouseButton btn) const noexcept = 0;
			virtual bool isButtonReleased(MouseButton btn) const noexcept = 0;
	};
};
