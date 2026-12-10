#include "core.hpp"
#include <cstdint>
#include <glm/glm.hpp>
#include <memory>

namespace btd::core {
	Entity::Entity(uint32_t id) : id_(id) {}

	uint32_t Entity::id() const noexcept {
		return id_;
	}

	glm::vec2 Entity::position() const noexcept {
		return position_;
	}

	glm::vec2 Entity::velocity() const noexcept {
		return velocity_;
	}

	void Entity::setPosition(float x, float y) {
		position_ = {x, y};
	}

	void Entity::setVelocity(float x, float y) {
		velocity_ = {x, y};
	}

	bool Entity::preloadTexture(std::unique_ptr<btd::graphics::Texture> texture) {
		if(!texture) return false;

		texture_ = std::move(texture);
		return true;
	}

	void Entity::update(float deltaTime) {
		position_ += velocity_ * deltaTime;
	}
};
