#pragma once

#include "Ray.h"

class Object
{
public:
    Object(const glm::vec3& position, std::shared_ptr<Material> material) :
        m_position{ position },
        m_material{ material }
    { }

    virtual ~Object() = default;

    virtual bool Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const = 0;

protected:
    glm::vec3 m_position{};
    std::shared_ptr<Material> m_material;
};

class Sphere : public Object
{
public:
    Sphere(const glm::vec3& position, float radius, std::shared_ptr<Material> material) :
        Object{ position, material },
        m_radius{ radius }
    { }

    bool Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const override;

private:
    float m_radius{ 1 };
};

class Plane : public Object
{
public:
    Plane(const glm::vec3& position, const glm::vec3& normal, std::shared_ptr<Material> material) :
        Object{ position, material },
        m_normal{ normal }
    { }

    bool Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const override;

private:
    glm::vec3 m_normal{ 0, 1, 0 };
};