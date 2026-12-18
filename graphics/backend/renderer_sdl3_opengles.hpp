#include "../include/renderer.hpp"

#ifdef BTD_BACKEND_GLES3
#include <GLES3/gl3.h>
#elif defined(BTD_BACKEND_GLAD)
#include <glad/gl.h>
#endif

#include <SDL3/SDL_video.h>
#include <cstdint>
#include <string>

namespace btd::graphics {
	class SDL3OpenGLES : public Renderer {
		private:
			SDL_Window *window_ = nullptr;
			SDL_GLContext glContext_{};
			std::string vertexShaderSource_ = "";
			std::string fragmentShaderSource_ = "";
			GLuint vertexShader_{};
			GLuint fragmentShader_{};
			GLuint program_{};
			GLuint VAO{};
			GLuint VBO{};
			GLuint EBO{};
			GLint projectionLocation_{};
			GLint modelLocation_{};
			bool initialized_ = false;
			bool loadShadersSources();
			bool compileShaders();
			bool createProgram();
			bool createBuffers();
		public:
			SDL3OpenGLES(std::string title, uint32_t w, uint32_t h);
			~SDL3OpenGLES();
			void pollEvents(btd::io::InputManager &inputManager) override;
			bool shouldClose() const override;
			void beginFrame() override;
			void endFrame() override;
			void draw(const btd::graphics::Texture &texture, int x, int y) override;
			bool initialized() const noexcept override;
	};
};
