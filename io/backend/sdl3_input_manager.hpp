#pragma once

#include "../include/input_manager.hpp"

namespace btd::io {
	class SDL3InputManager : public InputManager {
		public:
			SDL3InputManager();
			Keyboard & keyboard() noexcept override;
			Mouse & mouse() noexcept override;
			void update() override;
	};
};
