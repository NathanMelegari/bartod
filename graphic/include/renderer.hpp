#pragma once

#include <string>
#include <cstdint>
#include <memory>

namespace btd::graphic {
	class Renderer {
		protected:
			std::string title_;
			uint32_t width_;
			uint32_t height_;
			bool shouldClose_ = false;
		public:
			Renderer(std::string title, uint32_t w, uint32_t h);
			~Renderer() = default;
			virtual void pollEvents();
			virtual bool shouldClose() const;
			virtual void beginFrame();
			virtual void endFrame();
	};

	std::unique_ptr<Renderer> createRenderer(std::string title, uint32_t w, uint32_t h);
};
