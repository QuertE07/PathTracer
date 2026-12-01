#include <glm/glm.hpp>

struct Ray
{
    glm::vec3 origin{};
    glm::vec3 direction{};

    Ray() = default;
    Ray(glm::vec3 origin, glm::vec3 direction) { this->origin = origin; this->direction = direction; }

    const glm::vec3& at(float t) { return origin + direction * t; }
    const glm::vec3& operator * (float t) { return origin + direction * t; }
};