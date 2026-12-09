#include "Camera.h"

Ray Camera::GetRay(const glm::vec2& uv) const
{
    Ray ray;
    
    // Set the ray origin
    ray.origin = m_eye;

    // Calculate the ray direction
    ray.direction = glm::normalize(m_lowerLeft + m_horizontal * uv.x + m_vertical * uv.y - m_eye);

    return ray;
}

void Camera::CalculateViewport()
{
    // Calculate the viewport dimensions
    float viewportHeight = 2.0f;
    float viewportWidth = viewportHeight * m_aspectRatio;

    // Calculate the horizontal viewport vector
    m_horizontal = m_right * viewportWidth;

    // Calculate the vertical viewport vector
    m_vertical = m_up * viewportHeight;

    // Calculate the lower-left viewport position
    glm::vec3 viewportCenter = m_eye + m_forward;
    m_lowerLeft = viewportCenter - (m_horizontal * 0.5f) - (m_vertical * 0.5f);
}