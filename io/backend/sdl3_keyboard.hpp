#pragma once

#include "../include/keyboard.hpp"
#include <SDL3/SDL_scancode.h>
#include <array>

namespace btd::io {
	class SDL3Keyboard : public btd::io::Keyboard {
		private:
			std::array<bool, SDL_SCANCODE_COUNT> current_{};
			std::array<bool, SDL_SCANCODE_COUNT> previous_{};
			std::array<bool, SDL_SCANCODE_COUNT> pressed_{};
			std::array<bool, SDL_SCANCODE_COUNT> released_{};
			SDL_Scancode toSDLScancode(Key key) const noexcept;
		public:
			void beginFrame() noexcept override;
			void processEvent(const SDL_Event *event) noexcept override;
			bool isKeyPressed(Key key) const noexcept override;
			bool isKeyDown(Key key) const noexcept override;
			bool isKeyReleased(Key key) const noexcept override;
	};
};
