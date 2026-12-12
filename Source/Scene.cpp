#include "Scene.h"
#include "Material.h"
#include "Random.h"

#include <iostream>

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples)
{
    if (numSamples < 1) numSamples = 1;

    int height = framebuffer.GetHeight();
    int width = framebuffer.GetWidth();

    // Trace rays of all screen pixels
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            glm::vec3 color{ 0.0f, 0.0f, 0.0f };

            for (size_t i = 0; i < numSamples; i++)
            {
                glm::vec2 offset{ Random::GetFloat(), Random::GetFloat() };

                // Convert pixel coordinates to UV coordinates
                glm::vec2 uv = { ((float)x + offset.x) / width, 1.0f - ((float)y + offset.y) / height };

                // generate ray from camera through viewport
                Ray ray = camera.GetRay(uv);

                // trace ray
                color += Trace(ray, 5);
            }

            glm::vec3 pixelColor = glm::vec3{ color.r / numSamples, color.g / numSamples, color.b / numSamples };

            framebuffer.SetPixel(x, y, pixelColor);
        }
        std::cout << y << std::endl;
    }

    // Upload the pixel data to the SDL texture
    framebuffer.Update();
}

glm::vec3 Scene::Trace(const Ray& ray, int depth)
{
    if (depth == 0) return { 0.0f, 0.0f, 0.0f };

    // find the closest object intersected by this ray
    HitRecord record;
    bool hit = false;
    float closest = std::numeric_limits<float>::infinity();

    for (auto& object : m_objects)
    {
        if (object->Hit(ray, 0.01f, closest, record))
        {
            closest = record.t;
            hit = true;
        }
    }

    // get color from ray
    if (hit)
    {
        glm::vec3 attenuation;
        Ray scatter;

        if (record.material->Scatter(ray, record, attenuation, scatter))
            return attenuation * Trace(scatter, depth - 1);

        return record.material->GetEmission();
    }

    return GetSkyColor(ray);
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
	// Normalize the ray direction
	glm::vec3 nDirection = glm::normalize(ray.direction);

	// Remap the vertical direction to a range of 0 to 1
	float t = (ray.direction.y + 1) * 0.5f;

	// Return the interpolated color
	glm::vec3 rayColor = glm::mix(m_skyBottom, m_skyTop, t);

	return rayColor;
}
