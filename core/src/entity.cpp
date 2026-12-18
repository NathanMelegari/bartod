#include "../include/entity.hpp"
#include "../../graphics/include/texture.hpp"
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

	const graphics::Texture& Entity::texture() {
		return *texture_;
	}

	void Entity::update(float deltaTime) {
		position_ += velocity_ * deltaTime;
	}
};
