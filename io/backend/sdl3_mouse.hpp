#pragma once

#include "../include/mouse.hpp"
#include <SDL3/SDL_events.h>
#include <array>
#include <cstddef>
#include <cstdint>
#include <glm/glm.hpp>

namespace btd::io {
	class SDL3Mouse : public Mouse {
		private:
			static constexpr std::size_t BUTTON_COUNT = 3;
			std::array<bool, BUTTON_COUNT> current_{};
			std::array<bool, BUTTON_COUNT> previous_{};
			std::array<bool, BUTTON_COUNT> pressed_{};
			std::array<bool, BUTTON_COUNT> released_{};
			int indexSDLButton(uint8_t b) const noexcept;
			int indexMouseButton(MouseButton btn) const noexcept;
		public:
			glm::vec2 position() const noexcept override;
			void beginFrame() noexcept override;
			void processEvent(const SDL_Event *event) noexcept override;
			bool isButtonPressed(MouseButton btn) const noexcept override;
			bool isButtonDown(MouseButton btn) const noexcept override;
			bool isButtonReleased(MouseButton btn) const noexcept override;
	};
};
