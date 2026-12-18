#include "../include/renderer.hpp"
#include "../backend/renderer_sdl3_opengles.hpp"
#include <memory>
#include <string>
#include <cstdint>

namespace btd::graphics {
	Renderer::Renderer(std::string title, uint32_t w, uint32_t h) {
		title_ = std::move(title);
		width_ = w;
		height_ = h;
	}

	std::unique_ptr<Renderer> createRenderer(const std::string &title, uint32_t w, uint32_t h) {
		if(title.empty() || w < 50 || h < 50) return nullptr;
		
		auto renderer = std::make_unique<SDL3OpenGLES>(title, w, h);
		if(!renderer->initialized()) return nullptr;

		return renderer;
	}
};
