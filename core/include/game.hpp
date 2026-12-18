#pragma once

#include "../../graphics/include/renderer.hpp"
#include "../include/scene.hpp"
#include "../../io/include/input_manager.hpp"
#include <memory>
#include <chrono>
#include <vector>
#include <string>

namespace btd::core {
	class Game {
		private:
			std::unique_ptr<btd::graphics::Renderer> renderer_ = nullptr;
			std::unique_ptr<btd::io::InputManager> inputManager_ = nullptr;
			std::chrono::duration<float> deltaTime_{0.0f};
			std::chrono::steady_clock::time_point lastFrame_;
			bool runningStatus_ = true;
			std::vector<std::unique_ptr<Scene>> scenes_;
			Scene *currentScene_ = nullptr;
		public:
			Game(std::string title, uint32_t w, uint32_t h);
			~Game() = default;
			bool addScene(std::unique_ptr<Scene> scene);
			Scene *getCurrentScene() const;
			bool setCurrentScene(const std::string& identifier);
			void run();
	};
};
