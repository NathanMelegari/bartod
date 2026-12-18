#include "../include/scene.hpp"
#include <string>
#include <memory>
#include <cstdint>

namespace btd::core {
	Scene::Scene(std::string identifier) : identifier_(std::move(identifier)), entities_() {}

	const std::string& Scene::identifier() const noexcept {
		return identifier_;
	}

	bool Scene::addEntity(std::unique_ptr<Entity> entity) {
		if(!entity) return false;

		entities_.push_back(std::move(entity));
		return true;
	}

	Entity *Scene::getEntity(uint32_t id) {

		for(auto& e : entities_) {
			if(e->id() == id) return e.get();
		}

		return nullptr;
	}

	void Scene::update(float deltaTime) {
		for(const auto& e : entities_) {
			e->update(deltaTime);
		}
	}

	void Scene::render(graphics::Renderer& renderer) {
		for(const auto& e : entities_) {
			renderer.draw(e->texture(), e->position().x, e->position().y);
		}
	}
};
