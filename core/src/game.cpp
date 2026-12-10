#include "core.hpp"
#include <string>
#include <cstdint>
#include <chrono>
#include <vector>
#include <thread>
#include <algorithm>

namespace btd::core {
	Game::Game(const std::string& title, uint32_t w, uint32_t h) {
		if(title.empty() || w < 50 || h < 50) return;

		renderer_ = btd::graphics::createRenderer(std::move(title), w, h);
		lastFrame_ = std::chrono::steady_clock::now();
	}

	Game::~Game() {}

	bool Game::addScene(std::unique_ptr<Scene> scene) {
		if(scene == nullptr) return false;

		scenes_.push_back(std::move(scene));
		return true;
	}

	Scene *Game::getCurrentScene() const {
		return currentScene_;
	}

	bool Game::setCurrentScene(const std::string& identifier) {
		if(identifier.empty()) return false;

		for(auto& scene : scenes_) {
			if(scene->identifier() == identifier) {
				currentScene_ = scene.get();
				return true;
			}
		}

		return false;
	}

	void Game::run() {
		if(!renderer_ || !currentScene_) return;

		while(runningStatus_) {
			const auto now = std::chrono::steady_clock::now();
			deltaTime_ = std::min(std::chrono::duration<float>(now - lastFrame_),
					std::chrono::duration<float>(0.1f));
			lastFrame_ = now;

			currentScene_->input(*renderer_);
			currentScene_->update(deltaTime_.count());

			renderer_->beginFrame();
			currentScene_->render(*renderer_);
			renderer_->endFrame();

			std::this_thread::sleep_for(std::chrono::milliseconds(6));
		}
	}
};
