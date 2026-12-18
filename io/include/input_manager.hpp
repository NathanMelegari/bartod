#pragma once

#include "keyboard.hpp"
#include "mouse.hpp"
#include <memory>

namespace btd::io {
	class InputManager {
		protected:
			std::unique_ptr<Keyboard> keyboard_;
			std::unique_ptr<Mouse> mouse_;
		public:
			virtual ~InputManager() = default;
			virtual Keyboard& keyboard() noexcept = 0;
			virtual Mouse& mouse() noexcept = 0;
			virtual void update() = 0;
	};

	std::unique_ptr<InputManager> createInputManager();
};
