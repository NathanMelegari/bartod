#include "graphics.hpp"
#include <string>
#include <memory>
#include <cstdint>

namespace btd::graphics {
	Renderer::Renderer(std::string title, uint32_t w, uint32_t h) {
		title_ = std::move(title);
		width_ = w;
		height_ = h;
	}

	void Renderer::beginFrame() {}
	void Renderer::endFrame() {}
	void Renderer::pollEvents() {}
	void Renderer::shouldClose() const {}
};
