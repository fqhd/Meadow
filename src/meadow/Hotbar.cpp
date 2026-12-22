#include "Hotbar.hpp"
#include "InputManager.hpp"
#include <algorithm>

void Hotbar::update() {
	selectorIndex -= InputManager::getDeltaMouseWheel();
	if (selectorIndex < 0) {
		selectorIndex = 8;
	}
	selectorIndex %= 9;
}

void Hotbar::render() {
	// Helper to scale color components
	auto scaleColor = [](ColorRGBA8 color, float factor) -> ColorRGBA8 {
		return ColorRGBA8(
			std::min(255, int(color.r * factor)),
			std::min(255, int(color.g * factor)),
			std::min(255, int(color.b * factor)),
			color.a
		);
	};

	// Hotbar background with shadow and border
	// Shadow
	GUIRenderer::drawRect(glm::vec4(600, 4, 728, 108), ColorRGBA8(0, 0, 0, 128));
	// Background
	GUIRenderer::drawRect(glm::vec4(596, 8, 728, 108), ColorRGBA8(87, 38, 0));
	// Border (4px) around background
	ColorRGBA8 borderColor(60, 30, 0, 255);
	GUIRenderer::drawRect(glm::vec4(596, 8, 728, 4), borderColor); // top
	GUIRenderer::drawRect(glm::vec4(596, 112, 728, 4), borderColor); // bottom
	GUIRenderer::drawRect(glm::vec4(596, 8, 4, 108), borderColor); // left
	GUIRenderer::drawRect(glm::vec4(1320, 8, 4, 108), borderColor); // right

	// Render each slot
	for (int i = 0; i < 9; i++) {
		float x = 608 + i * 80;
		float y = 24;
		float slotSize = 64;
		float innerSize = 60;
		float innerOffset = 2;

		ColorRGBA8 itemColor = colors[i];
		ColorRGBA8 highlightColor = scaleColor(itemColor, 1.3f);
		ColorRGBA8 shadowColor = scaleColor(itemColor, 0.7f);
		ColorRGBA8 slotBorderColor(30, 30, 30, 255);

		// Slot outer border (2px)
		GUIRenderer::drawRect(glm::vec4(x, y, slotSize, 2), slotBorderColor); // top
		GUIRenderer::drawRect(glm::vec4(x, y + slotSize - 2, slotSize, 2), slotBorderColor); // bottom
		GUIRenderer::drawRect(glm::vec4(x, y, 2, slotSize), slotBorderColor); // left
		GUIRenderer::drawRect(glm::vec4(x + slotSize - 2, y, 2, slotSize), slotBorderColor); // right

		// Inner background (item color)
		GUIRenderer::drawRect(glm::vec4(x + innerOffset, y + innerOffset, innerSize, innerSize), itemColor);

		// Bevel: highlight on top and left (2px)
		GUIRenderer::drawRect(glm::vec4(x + innerOffset, y + innerOffset, innerSize, 2), highlightColor); // top
		GUIRenderer::drawRect(glm::vec4(x + innerOffset, y + innerOffset, 2, innerSize), highlightColor); // left

		// Bevel: shadow on bottom and right (2px)
		GUIRenderer::drawRect(glm::vec4(x + innerOffset, y + innerOffset + innerSize - 2, innerSize, 2), shadowColor); // bottom
		GUIRenderer::drawRect(glm::vec4(x + innerOffset + innerSize - 2, y + innerOffset, 2, innerSize), shadowColor); // right

		// Selector outline for the selected slot
		if (i == selectorIndex) {
			ColorRGBA8 selectorColor(255, 255, 200, 255); // bright yellowish-white
			float selectorThickness = 4.0f;
			float selectorOffset = 4.0f; // outside the slot border

			// Draw a 4px border around the entire slot (including its 2px border)
			// Top
			GUIRenderer::drawRect(glm::vec4(x - selectorOffset, y - selectorOffset, slotSize + 2 * selectorOffset, selectorThickness), selectorColor);
			// Bottom
			GUIRenderer::drawRect(glm::vec4(x - selectorOffset, y + slotSize, slotSize + 2 * selectorOffset, selectorThickness), selectorColor);
			// Left
			GUIRenderer::drawRect(glm::vec4(x - selectorOffset, y - selectorOffset, selectorThickness, slotSize + 2 * selectorOffset), selectorColor);
			// Right
			GUIRenderer::drawRect(glm::vec4(x + slotSize, y - selectorOffset, selectorThickness, slotSize + 2 * selectorOffset), selectorColor);
		}
	}
}
