#pragma once

#include <glm/glm.h>
#include <cstdint>

namespace btd::core {
	class Entity {
		private:
			uint32_t id_;
			glm::vec2 position_{0.0f, 0.0f};
			glm::vec2 velocity_{0.0f, 0.0f};
			std::unique_ptr<btd::graphic::Texture> texture = nullptr;
		public:
			Entity(uint32_t id);
			virtual ~Entity() = default;
			uint32_t id() const noexcept;
			glm::vec2 position() const noexcept;
			glm::vec2 velocity() const noexcept;
			void setPosition(float x, float y);
			void setVelocity(float x, float y);
			bool loadTexture(std::unique_ptr<btd::graphic::Texture> texture);
			virtual void update(float deltaTime);
	};
};
