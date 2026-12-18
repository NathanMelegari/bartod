#include "texture_sdl3_opengles.hpp"
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_surface.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>
#include <string>
#include <GLES3/gl3.h>

namespace btd::graphics {
	TextureSDL3OpenGL::TextureSDL3OpenGL(const std::string& path) : Texture() {
		if(path.empty()) {
			std::cerr << "error: to create a texture you need a valid path to file\n";
			return;
		}

		SDL_Surface *rawSurface = IMG_Load(path.c_str());
		if(!rawSurface) {
			SDL_Log("%s", SDL_GetError());
			return;
		}

		SDL_Surface *surface = SDL_ConvertSurface(rawSurface, SDL_PIXELFORMAT_RGBA32);
		SDL_DestroySurface(rawSurface);

		if(!surface) {
			SDL_Log("%s", SDL_GetError());
			return;
		}

		GLuint textureID = 0;
		glGenTextures(1, &textureID);
		glBindTexture(GL_TEXTURE_2D, textureID);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, surface->w, surface->h, 0, GL_RGBA, GL_UNSIGNED_BYTE, surface->pixels);
		glGenerateMipmap(GL_TEXTURE_2D);

		id_ = textureID;
		width_ = surface->w;
		height_ = surface->h;

		glBindTexture(GL_TEXTURE_2D, 0);
		SDL_DestroySurface(surface);
	}

	TextureSDL3OpenGL::~TextureSDL3OpenGL() {
		glDeleteTextures(1, &id_);
	}
};
