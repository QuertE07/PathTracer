#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Scene.h"
#include "Object.h"
#include "Material.h"

#include <cstdlib>

int main(int argc, char* argv[])
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;

    constexpr float ASPECT_RATIO = (float)WIDTH / HEIGHT;

    Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

    Camera camera(ASPECT_RATIO);

    Scene scene{};

    std::shared_ptr<Material> lambertian_red = std::make_shared<Lambertian>(glm::vec3{ 1, 0, 0 });
    std::shared_ptr<Material> lambertian_blue = std::make_shared<Lambertian>(glm::vec3{ 0, 0, 1 });
    std::shared_ptr<Material> lambertian_white = std::make_shared<Lambertian>(glm::vec3{ 1, 1, 1 });
    std::shared_ptr<Material> metal_green = std::make_shared<Metal>(glm::vec3{ 0.8, 1, 0.8 }, 0.05f);
    std::shared_ptr<Material> metal_white = std::make_shared<Metal>(glm::vec3{ 1, 1, 1 }, 0.3f);
    std::shared_ptr<Material> dielectric_glass = std::make_shared<Dielectric>(glm::vec3{ 1.0f, 1.0f, 2.0f }, 2.5f);
    std::shared_ptr<Material> dielectric_coloredGlass = std::make_shared<Dielectric>(glm::vec3{ 0.5f, 0.8f, 1.0f }, 1.3f);
    std::shared_ptr<Material> emissive_white = std::make_shared<Emissive>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 4.0f);
    std::shared_ptr<Material> emissive_red = std::make_shared<Emissive>(glm::vec3{ 2.0f, 0.0f, 0.0f }, 3.0f);

    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 0, 0, -5 },
        1.0f,
        lambertian_red
    ));
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 4, 0, -5 },
        1.2f,
        lambertian_blue
    ));
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{-3, 0, -4.5 },
        0.8f,
        metal_green
    ));
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 2, 2, -4 },
        1.0f,
        metal_white
    ));
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -1, 1, -6 },
        1.4f,
        emissive_red
    ));
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 1, 2, -8 },
        2.0f,
        emissive_white
    ));
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -2, 1, -3 },
        0.8f,
        dielectric_glass
    ));
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 1.5, 0, -3 },
        0.6f,
        dielectric_coloredGlass
    ));
    scene.AddObject(std::make_unique<Plane>(
        glm::vec3{ 0, -0.75, 0 },
        glm::vec3{ 0, 1, 0 },
        lambertian_white
    ));

    scene.Render(framebuffer, camera, 128);

    bool quit = false;
    while (!quit)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                quit = true;

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.scancode == SDL_SCANCODE_ESCAPE)
                quit = true;
        }

        if (quit) break;

        // Clear the framebuffer to black
        // framebuffer.Clear();

        // upload the pixel data to the SDL texture.
        framebuffer.Update();

        // Display the framebuffer texture
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}