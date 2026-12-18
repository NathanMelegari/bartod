#pragma once

#include "../include/texture.hpp"
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>
#include <string>

namespace btd::graphics {
	class TextureSDL3OpenGL : public Texture {
		public:
			TextureSDL3OpenGL(const std::string& path);
			~TextureSDL3OpenGL() override;
	};
};
