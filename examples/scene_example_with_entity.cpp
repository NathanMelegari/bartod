#include "bartod.hpp"
#include <memory>

class EntityExample : public btd::core::Entity {
	Player() : btd::core::Entity(1) {
		texture_ = btd::graphics::createTexture("entity.png");
	}
};

class SceneExample : public btd::core::Scene {
	SceneExample() : btd::core::Scene("SceneExample") {
		addEntity(std::make_unique<EntityExample>());
	}

	input(btd::io::InputManager& input) override {
		auto entity = getEntity(1);

		if(input.keyboard().isKeyDown(btd::io::Key::W)) {
			entity->setPosition(entity->position().x, entity->position().y - 10);
		}
		if(input.keyboard().isKeyDown(btd::io::Key::S)) {
			entity->setPosition(entity->position().x, entity->position().y + 10);
		}
		if(input.keyboard().isKeyDown(btd::io::Key::A)) {
			entity->setPosition(entity->position().x - 10, entity->position().y);
		}
		if(input.keyboard().isKeyDown(btd::io::Key::D)) {
			entity->setPosition(entity->position().x + 10, entity->position().y);
		}
	}

	update(float deltaTime) {
		for(const auto& e : entities_) {
			e->position() += e->velocity() * deltaTime;
		}
	}

	render(btd::graphics::Renderer& renderer) {
		for(const auto& e : entities_) {
			renderer.draw(e->texture());
		}
	}
};

int main() {
	auto game = std::make_unique<btd::core::Game>();

	game->addScene(std::make_unique<SceneExample>());
	game->setCurrentScene("SceneExample");
	game->run();

	return 0;
}
