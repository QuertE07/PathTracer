#include "Scene.h"

void Scene::Render(Framebuffer& framebuffer, Camera& camera)
{
    int height = framebuffer.GetHeight();
    int width = framebuffer.GetWidth();

    // Trace rays of all screen pixels
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            // Convert pixel coordinates to UV coordinates
            glm::vec2 uv = { (x + 0.5f) / width, 1.0f - (y + 0.5f) / height };

            // Generate a ray using the camera
            Ray ray = camera.GetRay(uv);

            // Initialize intersection information.
            HitRecord record;
            bool hit = false;
            float closestT = 1000.0f;

            // Test the ray against each object.
            for (auto& object : m_objects)
            {
                if (object->Hit(ray, 0.0f, closestT, record))
                {
                    closestT = record.t;
                    hit = true;
                }
            }

            // Determine the pixel color.
            glm::vec3 color = (hit) ? record.color : GetSkyColor(ray);

            // Set the framebuffer pixel to the color
            framebuffer.SetPixel(x, y, color);
        }
    }

    // Upload the pixel data to the SDL texture
    framebuffer.Update();
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
	// Normalize the ray direction
	glm::vec3 nDirection = glm::normalize(ray.direction);

	// Remap the vertical direction to a range of 0 to 1
	float t = (ray.direction.y + 1) * 0.5;

	// Define the white and sky blue colors
	glm::vec3 skyBlue = { 0.5, 0.7, 1.0 };
	glm::vec3 white = { 1.0, 1.0, 1.0 };

	// Return the interpolated color
	glm::vec3 rayColor = glm::mix(m_skyBottom, m_skyTop, t);

	return rayColor;
}
