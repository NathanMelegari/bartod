#pragma once

#include <cstdint>
#include <string>

namespace btd::graphic {
	class Texture {
		private:
			uint32_t id_;
			uint32_t width_;
			uint32_t height_;
		public:
			explicit Texture(uint32_t id, uint32_t width, uint32_t height, const std::string& path);
			~Texture() = default;
			uint32_t id() const noexcept;
			uint32_t width() const noexcept;
			uint32_t height() const noexcept;
	};
};
