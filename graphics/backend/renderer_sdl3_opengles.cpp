#include "renderer_sdl3_opengles.hpp"

// This module runs with two possible backend in currently version: OpenGL ES 3.3 and OpenGL 3.3
// So in some places I use macros to define especific implementations
//

#ifdef defined(BTD_BACKEND_GLES3)
#include <GLES3/gl3.h>
#else
#include <glad/glad.h>
#endif

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_video.h>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <glm/glm.hpp>
#include <sstream>
#include <string>

namespace btd::graphics {
	SDL3OpenGLES::SDL3OpenGLES(std::string title, uint32_t w, uint32_t h) :
		Renderer(std::move(title), w, h) {

		if(!SDL_Init(SDL_INIT_VIDEO)) return;

#ifdef BTD_BACKEND_GLES3
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
#else
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
#endif
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);

		window_ = SDL_CreateWindow(title_.c_str(), width_, height_,
				SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
		if(!window_) return;

		glContext_ = SDL_GL_CreateContext(window_);
		if(!glContext_) return;

#ifdef BTD_BACKEND_GLAD
		if(gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress) == 0) {
			return;
		}
#endif

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		if(!SDL_GL_MakeCurrent(window_, glContext_)) {
			SDL_Log("%s", SDL_GetError());
			return;
		}

		if(!SDL_GL_SetSwapInterval(1)) {
			SDL_Log("%s", SDL_GetError());
		}

		if(!loadShadersSources()) return;
		if(!compileShaders()) return;
		if(!createProgram()) return;
		if(!createBuffers()) return;

		initialized_ = true;
	}

	SDL3OpenGLES::~SDL3OpenGLES() {
		if(glContext_) {
			SDL_GL_MakeCurrent(window_, glContext_);
			if(EBO) glDeleteBuffers(1, &EBO);
			if(VBO) glDeleteBuffers(1, &VBO);
			if(VAO) glDeleteVertexArrays(1, &VAO);
			if(program_) glDeleteProgram(program_);
			SDL_GL_DestroyContext(glContext_);
		}

		if(window_) SDL_DestroyWindow(window_);
		SDL_Quit();
	}

	void SDL3OpenGLES::pollEvents(io::InputManager& inputManager) {
		SDL_Event event;
		while(SDL_PollEvent(&event)) {
			switch(event.type) {
				case SDL_EVENT_QUIT:
					shouldClose_ = true;
					break;

				case SDL_EVENT_KEY_DOWN:
				case SDL_EVENT_KEY_UP:
					inputManager.keyboard().processEvent(&event);
					break;

				case SDL_EVENT_MOUSE_BUTTON_DOWN:
				case SDL_EVENT_MOUSE_BUTTON_UP:
					inputManager.mouse().processEvent(&event);
					break;
			}
		}
	}

	bool SDL3OpenGLES::shouldClose() const {
		return shouldClose_;
	}

	bool SDL3OpenGLES::loadShadersSources() {

#ifdef BTD_BACKEND_GLES3
		std::ifstream vertexSource("../shaders/vertex_gles3.glsl");
#else
		std::ifstream vertexSource("../shaders/vertex_glad.glsl");
#endif
		if(!vertexSource.is_open()) {
			return false;
		}

		std::ostringstream vertexStringStream;
		vertexStringStream << vertexSource.rdbuf();

		vertexShaderSource_ = vertexStringStream.str();

#ifdef BTD_BACKEND_GLES3
		std::ifstream fragmentSource("../shaders/fragment_gles3.glsl");
#else
		std::ifstream fragmentSource("../shaders/fragment_glad.glsl");
#endif
		if(!fragmentSource.is_open()) {
			return false;
		}

		std::ostringstream fragmentStringStream;
		fragmentStringStream << fragmentSource.rdbuf();

		fragmentShaderSource_ = fragmentStringStream.str();

		return true;
	}

	bool SDL3OpenGLES::compileShaders() {
		vertexShader_ = glCreateShader(GL_VERTEX_SHADER);
		const char *vertexSource = vertexShaderSource_.c_str();
		glShaderSource(vertexShader_, 1, &vertexSource, nullptr);
		glCompileShader(vertexShader_);

		GLint success = 0;
		glGetShaderiv(vertexShader_, GL_COMPILE_STATUS, &success);
		if(!success) {
			char log[512];
			glGetShaderInfoLog(vertexShader_, sizeof(log), nullptr, log);
			SDL_Log("%s", log);
			return false;
		}

		fragmentShader_ = glCreateShader(GL_FRAGMENT_SHADER);
		const char *fragmentSource = fragmentShaderSource_.c_str();
		glShaderSource(fragmentShader_, 1, &fragmentSource, nullptr);
		glCompileShader(fragmentShader_);

		success = 0;
		glGetShaderiv(fragmentShader_, GL_COMPILE_STATUS, &success);
		if(!success) {
			char log[512];
			glGetShaderInfoLog(fragmentShader_, sizeof(log), nullptr, log);
			SDL_Log("%s", log);
			return false;
		}

		return true;
	}

	bool SDL3OpenGLES::createProgram() {
		program_ = glCreateProgram();
		glAttachShader(program_, vertexShader_);
		glAttachShader(program_, fragmentShader_);
		glLinkProgram(program_);

		GLint success = GL_FALSE;
		glGetProgramiv(program_, GL_LINK_STATUS, &success);
		if(!success) {
			char log[512];
			glGetProgramInfoLog(program_, sizeof(log), nullptr, log);
			SDL_Log("%s", log);
			return false;
		}

		glDeleteShader(fragmentShader_);
		glDeleteShader(vertexShader_);

		glUseProgram(program_);
		projectionLocation_ = glGetUniformLocation(program_, "uProjection");
		modelLocation_ = glGetUniformLocation(program_, "uModel");
		glUniform1i(glGetUniformLocation(program_, "ourTexture"), 0);

		return true;
	}

	static float vertices[] = {
		-0.5f,  0.5f, 0.0f, 0.0f,
		-0.5f, -0.5f, 0.0f, 1.0f,
		0.5f, -0.5f, 1.0f, 1.0f,
		0.5f,  0.5f, 1.0f, 0.0f
	};

	static uint32_t indices[] = {
		0, 1, 3,
		1, 2, 3
	};

	bool SDL3OpenGLES::createBuffers() {
		glGenVertexArrays(1, &VAO);
		glGenBuffers(1, &VBO);
		glGenBuffers(1, &EBO);

		glBindVertexArray(VAO);

		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

		return true;
	}

	void SDL3OpenGLES::beginFrame() {
		int width, height = 0;
		SDL_GetWindowSizeInPixels(window_, &width, &height);
		glViewport(0, 0, width, height);

		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(program_);

		glBindVertexArray(VAO);
		glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);

		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
		glEnableVertexAttribArray(1);

		float projection[16] = {
			2.0f / width, 0.0f, 0.0f, 0.0f,
			0.0f, -2.0f / height, 0.0f, 0.0f,
			0.0f, 0.0f, -1.0f, 0.0f,
			-1.0f, 1.0f, 0.0f, 1.0f
		};

		glUniformMatrix4fv(projectionLocation_, 1, GL_FALSE, projection);
	}

	void SDL3OpenGLES::endFrame() {
		SDL_GL_SwapWindow(window_);
	}

	void SDL3OpenGLES::draw(const Texture& texture, int x, int y) {
		float width = static_cast<float>(texture.width());
		float height = static_cast<float>(texture.height());

		float model[16] = {
			width, 0.0f, 0.0f, 0.0f,
			0.0f, -height, 0.0f, 0.0f,
			0.0f, 0.0f, 1.0f, 0.0f,
			x + width / 2.0f, y + height / 2.0f, 0.0f, 1.0f
		};

		glUniformMatrix4fv(modelLocation_, 1, GL_FALSE, model);

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texture.id());

		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
	}

	bool SDL3OpenGLES::initialized() const noexcept {
		return initialized_;
	}
};
