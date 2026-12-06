#include <cstdint>
#include <vector>
#include <iostream>
#include <stb/stb_image_write.h>

int main() {
	constexpr int image_width = 256;
	constexpr int image_height = 256;
	constexpr int image_components = 3;

	std::vector<std::uint8_t> pixels(image_width * image_height * image_components);

	for (int h = 0; h < image_height; ++h) {
		for (int w = 0; w < image_width; ++w) {
			const int i = (h * image_width + w) * image_components;
			pixels[i + 0] = 128;
			pixels[i + 1] = 128;
			pixels[i + 2] = 128;
		}
	}

	if (!stbi_write_png(
		"out.png",
		image_width,
		image_height,
		image_components,
		pixels.data(),
		image_width * image_components
	)) {
		return 1;
	}
}