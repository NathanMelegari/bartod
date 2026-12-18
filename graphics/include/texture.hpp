#pragma once

#include <cstdint>
#include <memory>
#include <string>

namespace btd::graphics {
	class Texture {
		protected:
			uint32_t id_;
			uint32_t width_;
			uint32_t height_;
		public:
			explicit Texture();
			virtual ~Texture() = default;
			uint32_t id() const noexcept;
			uint32_t width() const noexcept;
			uint32_t height() const noexcept;
	};

	std::unique_ptr<Texture> createTexture(const std::string& path);
};
