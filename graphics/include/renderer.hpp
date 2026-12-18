#pragma once

#include "../../io/include/input_manager.hpp"
#include "texture.hpp"
#include <string>
#include <cstdint>
#include <memory>

#define BTD_BACKEND_GLES3 0
#define BTD_BACKEND_GLAD 1

namespace btd::graphics {
	class Renderer {
		protected:
			std::string title_;
			uint32_t width_;
			uint32_t height_;
			bool shouldClose_ = false;
		public:
			Renderer(std::string title, uint32_t w, uint32_t h);
			virtual ~Renderer() = default;
			virtual void pollEvents(btd::io::InputManager& inputManager) = 0;
			virtual bool shouldClose() const = 0;
			virtual void beginFrame() = 0;
			virtual void endFrame() = 0;
			virtual void draw(const btd::graphics::Texture& texture, int x, int y) = 0;
			virtual bool initialized() const noexcept = 0;
	};

	std::unique_ptr<Renderer> createRenderer(const std::string& title, uint32_t w, uint32_t h);
};
