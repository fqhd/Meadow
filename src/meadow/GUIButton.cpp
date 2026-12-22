#include "GUIButton.hpp"
#include "Utils.hpp"
#include "Window.hpp"

void GUIButton::init(const glm::vec4& destRect, ColorRGBA8 color) {
	m_baseColor = color;
	m_destRect = destRect;
	m_originalRect = destRect;
	m_shadowRect = destRect;
	m_targetRect = destRect;

	m_shadowRect.x += 8;
	m_shadowRect.y -= 8;
}

void GUIButton::update(float deltaTime) {
	m_currentColor = m_baseColor;
	m_isPressed = false;
	m_isHovered = false;
	glm::ivec2 mousePos = glm::floor(InputManager::getScaledMousePosition());

	if (Utils::isInside(mousePos, Utils::toScreenCoords(m_destRect, WINDOW_WIDTH, WINDOW_HEIGHT))) { // Mouse is inside the button
		m_isHovered = true;
		m_currentColor = ColorRGBA8(m_baseColor.r * 0.8f, m_baseColor.g * 0.8f, m_baseColor.b * 0.8f, m_baseColor.a);
		if (InputManager::isKeyDown(GLFW_MOUSE_BUTTON_LEFT)) {
			m_currentColor = ColorRGBA8(m_baseColor.r * 0.6f, m_baseColor.g * 0.6f, m_baseColor.b * 0.6f, m_baseColor.a);
		} else if (InputManager::isKeyReleased(GLFW_MOUSE_BUTTON_LEFT)) {
			m_isPressed = true;
		}
	}

	// No size animation - keep target rect as original
	m_targetRect = m_originalRect;

	// Animation (kept for any future use, but target equals original so no movement)
	m_destRect += (m_targetRect - m_destRect) * 24.0f * deltaTime;

	// Updating shadow position
	m_shadowRect = m_destRect + glm::vec4(8, -8, 0, 0);
}

void GUIButton::render() {
	GUIRenderer::drawRect(m_shadowRect, ColorRGBA8(0, 0, 0, 128)); // Rendering shadow
	GUIRenderer::drawRect(m_destRect, m_currentColor); // Rendering rect

	// Draw white border on hover
	if (m_isHovered) {
		const float thickness = 4.0f;
		float x = m_destRect.x;
		float y = m_destRect.y;
		float w = m_destRect.z;
		float h = m_destRect.w;
		ColorRGBA8 borderColor(255, 255, 255, 255);

		// Top border
		GUIRenderer::drawRect(glm::vec4(x, y - thickness, w, thickness), borderColor);
		// Bottom border
		GUIRenderer::drawRect(glm::vec4(x, y + h, w, thickness), borderColor);
		// Left border
		GUIRenderer::drawRect(glm::vec4(x - thickness, y, thickness, h), borderColor);
		// Right border
		GUIRenderer::drawRect(glm::vec4(x + w, y, thickness, h), borderColor);
	}
}

bool GUIButton::isPressed() {
	return m_isPressed;
}
