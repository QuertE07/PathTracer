#pragma once

#include <glm/glm.hpp>
#include <memory>

struct Ray
{
    glm::vec3 origin{};
    glm::vec3 direction{};

    Ray() = default;
    Ray(glm::vec3 origin, glm::vec3 direction) { this->origin = origin; this->direction = direction; }

    const glm::vec3& At(float t) const { return origin + direction * t; }
    const glm::vec3& operator * (float t) const { return origin + direction * t; }
};

struct HitRecord
{
    glm::vec3 point{};
    glm::vec3 normal{};
    float t = 0;
    std::shared_ptr<class Material> material;
};