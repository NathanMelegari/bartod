#pragma once

#include "../../graphics/include/renderer.hpp"
#include "../../graphics/include/texture.hpp"
#include <glm/glm.hpp>
#include <cstdint>
#include <memory>

namespace btd::core {
	class Entity {
		protected:
			uint32_t id_;
			glm::vec2 position_{0.0f, 0.0f};
			glm::vec2 velocity_{0.0f, 0.0f};
			std::unique_ptr<btd::graphics::Texture> texture_ = nullptr;
		public:
			explicit Entity(uint32_t id);
			virtual ~Entity() = default;
			uint32_t id() const noexcept;
			glm::vec2 position() const noexcept;
			glm::vec2 velocity() const noexcept;
			void setPosition(float x, float y);
			void setVelocity(float x, float y);
			const graphics::Texture& texture();
			virtual void update(float deltaTime);
	};
};
