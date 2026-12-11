#pragma once

#include "Framebuffer.h"
#include "Camera.h"
#include "Object.h"
#include <memory>

class Scene
{
public:
	Scene() = default;

	void Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples = 1);
	void AddObject(std::unique_ptr<Object> object) { m_objects.push_back(std::move(object)); }

private:
	glm::vec3 Trace(const Ray& ray, int depth);
	glm::vec3 GetSkyColor(const Ray& ray) const;

private:
	std::vector<std::unique_ptr<Object>> m_objects;
	glm::vec3 m_skyTop{ 0.3f, 0.2f, 0.5f };
	glm::vec3 m_skyBottom{ 0.2f, 0.1f, 0.2f };
};