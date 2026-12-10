#pragma once

#include "/graphic/renderer.hpp"
#include <string>
#include <vector>
#include <memory>

namespace btd::core {
	class Scene {
		private:
			std::string identifier_;
			std::vector<std::unique_ptr<Entity>> entities_;
		public:
			explicit Scene(std::string identifier);
			virtual ~Scene() = default;
			const std::string& identifier() const noexcept;
			bool addEntity(std::unique_ptr<Entity> entity);
			Entity *getEntity(uint32_t id);
			bool removeEntity(uint32_t id);
			virtual void input(btd::graphic::Renderer& renderer) = 0;
			virtual void update(float deltaTime) = 0;
			virtual void render(btd::graphic::Renderer& renderer) = 0;
	};
};
