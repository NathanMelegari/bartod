#include "../include/texture.hpp"
#include "../backend/texture_sdl3_opengles.hpp"
#include <cstdint>
#include <memory>

namespace btd::graphics {
	Texture::Texture() {}

	uint32_t Texture::id() const noexcept {
		return id_;
	}

	uint32_t Texture::width() const noexcept {
		return width_;
	}

	uint32_t Texture::height() const noexcept {
		return height_;
	}

	std::unique_ptr<Texture> createTexture(const std::string &path) {
		if(path.empty()) return nullptr;
		return std::make_unique<TextureSDL3OpenGL>(path);
	}
};
