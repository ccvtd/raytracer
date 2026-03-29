#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <typeinfo>
#include <deque>
#include <chrono>

#ifdef USE_SDL
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#endif

#include "raytracer/view.hpp"
// #include "raytracer/sphere.hpp"
#include "raytracer/plane.hpp"
#include "raytracer/point3D.hpp"
#include "raytracer/vector3D.hpp"


#include "nlohmann/json.hpp"
using json = nlohmann::json;



#ifdef USE_SDL
void main_sdl(raytracer::View& view);
#endif


namespace raytracer {

inline void from_json(const nlohmann::json& j, Point3D& p)
{
    p.x = j.at(0).get<float>();
    p.y = j.at(1).get<float>();
    p.z = j.at(2).get<float>();
}

inline void from_json(const nlohmann::json& j, Vector3D& v)
{
    v.dx = j.at(0).get<float>();
    v.dy = j.at(1).get<float>();
    v.dz = j.at(2).get<float>();
}

inline void from_json(const nlohmann::json& j, Color& c)
{
    c.r = j.at(0).get<unsigned char>() / 255.0;
    c.g = j.at(1).get<unsigned char>() / 255.0;
    c.b = j.at(2).get<unsigned char>() / 255.0;
}

} // namespace raytracer


std::unique_ptr<raytracer::Sphere> make_sphere(const json& j)
{
    return std::make_unique<raytracer::Sphere>(
        j.at("center").get<raytracer::Point3D>(),
        j.at("radius").get<float>(),
        j.at("color").get<raytracer::Color>()
    );
}

std::unique_ptr<raytracer::Plane> make_plane(const json& j)
{
    return std::make_unique<raytracer::Plane>(
        j.at("position").get<raytracer::Point3D>(),
        j.at("vector").get<raytracer::Vector3D>(),
        j.at("color").get<raytracer::Color>()
    );
}


void json_parser(const std::string& scene_filename, raytracer::View& view) {
    std::ifstream file(scene_filename);
    json j;
    file >> j;

    int width = j["window"]["width"];
    int height = j["window"]["height"];

    auto cam_pos = j["camera"]["initial_position"];
    auto cam_dir = j["camera"]["initial_direction"];
    
    auto light_pos = j["light"]["initial_position"];

    view.init(width, height, cam_pos.get<raytracer::Point3D>(), cam_dir.get<raytracer::Vector3D>(), light_pos.get<raytracer::Point3D>());

    // shapes

    for (const auto& s : j["shapes"]) {
        std::string type = s.at("type");
        if(type == "sphere") {
            view.add_sphere(make_sphere(s));
        }
        else if(type == "plane") {
            view.add_plane(make_plane(s));
        }
        else {
            throw std::runtime_error("Unknown shape type: " + type);
        }
    }

}


int main(int argc, char* argv[]) {

    if(argc < 2) {
        std::cerr << "Usage: " << argv[0] << "[options] <scene file>" << std::endl;
        exit(-1);
    }

    raytracer::View view;
    json_parser(argv[argc-1], view);

    bool headless = false;
    int iteration = 1;

    for (int i = 1; i < argc-1 && !headless; i++) {
        if (std::string(argv[i]) == "--headless") {
            headless = true;
        }
    }

    for (int i = 1; i < argc-1; i++) {
        if (std::string(argv[i]) == "--it") {
            iteration = atoi(argv[i+1]);
        }
    }

    #ifdef USE_SDL
        if(!headless) {
            main_sdl(view);
            return 0;
        }
    #endif

    std::chrono::duration<double> elapsed;
    double sum = 0;

    #ifdef USE_CUDA
        {
            auto start = std::chrono::high_resolution_clock::now();
            view.render();
            auto end = std::chrono::high_resolution_clock::now();

            elapsed = end - start;

            std::cout << "GPU warm-up rendering time: " << elapsed.count() << " seconds\n";
        }
    #endif

    for(int i = 0; i < iteration; i++) {
        auto start = std::chrono::high_resolution_clock::now();
        view.render();
        auto end = std::chrono::high_resolution_clock::now();

        elapsed = end - start;
        sum += elapsed.count();
    }
    
    std::cout << "Mean rendering time: " << sum / iteration << " seconds (" << iteration << " iterations)\n";


    auto start = std::chrono::high_resolution_clock::now();
    view.save_view();
    auto end = std::chrono::high_resolution_clock::now();

    elapsed = end - start;
    std::cout << "Writing time: " << elapsed.count() << " seconds\n";

    return 0;
}


#ifdef USE_SDL
void main_sdl(raytracer::View& view) {
    int width = view.get_width();
    int height = view.get_height();

    // ---- Initialize SDL ----
    if(SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL could not be initialized! SDL_Error: " << SDL_GetError() << "\n";
        exit(-1);
    }

    if(TTF_Init() < 0) {
        std::cerr << "SDL_ttf could not be initialized! SDL_ttf Error: " << TTF_GetError() << "\n";
        SDL_Quit();
        exit(-1);
    }

    SDL_Window* window = SDL_CreateWindow("Raytracer Viewer",
                                          SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED,
                                          width, height,
                                          SDL_WINDOW_SHOWN);

    if(!window) {
        std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << "\n";
        TTF_Quit();
        SDL_Quit();
        exit(-1);
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if(!renderer) {
        std::cerr << "Renderer could not be created! SDL_Error: " << SDL_GetError() << "\n";
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        exit(-1);
    }

    // Create texture for raytracer output
    SDL_Texture* texture = SDL_CreateTexture(renderer,
                                             SDL_PIXELFORMAT_RGB24,
                                             SDL_TEXTUREACCESS_STREAMING,
                                             width, height);

    if(!texture) {
        std::cerr << "Texture could not be created! SDL_Error: " << SDL_GetError() << "\n";
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        exit(-1);
    }

    // Load a font for FPS display
    TTF_Font* font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 24);
    if(!font) {
        std::cerr << "Failed to load font! SDL_ttf Error: " << TTF_GetError() << "\n";
        SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        exit(-1);
    }

    // Camera movement parameters
    const float move_speed = 500.0f;      // units per second
    const float rotate_speed = 1.5f;    // radians per second

    // Initialize camera vectors
    raytracer::Vector3D cam_dir = view.get_dir();  // normalized camera direction
    raytracer::Point3D cam_pos = view.get_pos();   // camera position

    Uint64 NOW = SDL_GetPerformanceCounter();
    Uint64 LAST = 0;
    double deltaTime = 0.0;
    bool quit = false;
    SDL_Event event;

    const int MAX_FRAMES = 60;
    std::deque<double> deltaTimes;
    double deltaTimeSum = 0.0;

    SDL_Color fpsColor = {255, 255, 0, 255};

    // ---- Main loop ----
    while(!quit) {
        LAST = NOW;
        NOW = SDL_GetPerformanceCounter();
        deltaTime = static_cast<double>(NOW - LAST) / SDL_GetPerformanceFrequency();
        double fps = 1.0 / deltaTime;
        deltaTimes.push_back(deltaTime);

        deltaTimeSum += deltaTime;

        if (deltaTimes.size() > MAX_FRAMES) {
            deltaTimeSum -= deltaTimes.front(); // remove oldest frame from sum
            deltaTimes.pop_front();             // remove oldest frame from deque
        }

        // Handle events
        while(SDL_PollEvent(&event)) {
            if(event.type == SDL_QUIT)
                quit = true;
        }

        // Keyboard movement
        const Uint8* keystate = SDL_GetKeyboardState(nullptr);
        raytracer::Vector3D right = normalize(cross(cam_dir, raytracer::Vector3D{0,1,0}));
        raytracer::Vector3D forward = normalize(raytracer::Vector3D{cam_dir.dx, 0, cam_dir.dz});

        if (keystate[SDL_SCANCODE_W]) cam_pos = cam_pos + forward * (move_speed * deltaTime);
        if (keystate[SDL_SCANCODE_S]) cam_pos = cam_pos + (-1*forward) * (move_speed * deltaTime);
        if (keystate[SDL_SCANCODE_A]) cam_pos = cam_pos + (-1*right) * (move_speed * deltaTime);
        if (keystate[SDL_SCANCODE_D]) cam_pos = cam_pos + right * (move_speed * deltaTime);
        if (keystate[SDL_SCANCODE_Q]) cam_pos.y += move_speed * deltaTime; // up
        if (keystate[SDL_SCANCODE_E]) cam_pos.y -= move_speed * deltaTime; // down
        if (keystate[SDL_SCANCODE_ESCAPE]) quit = true;

        // Arrow keys for rotation
        if (keystate[SDL_SCANCODE_RIGHT]) {
            float angle = rotate_speed * deltaTime;
            cam_dir = normalize(raytracer::Vector3D{
                cam_dir.dx * cos(angle) - cam_dir.dz * sin(angle),
                cam_dir.dy,
                cam_dir.dx * sin(angle) + cam_dir.dz * cos(angle)
            });
        }
        if (keystate[SDL_SCANCODE_LEFT]) {
            float angle = -rotate_speed * deltaTime;
            cam_dir = normalize(raytracer::Vector3D{
                cam_dir.dx * cos(angle) - cam_dir.dz * sin(angle),
                cam_dir.dy,
                cam_dir.dx * sin(angle) + cam_dir.dz * cos(angle)
            });
        }
        if (keystate[SDL_SCANCODE_UP]) {
            float angle = rotate_speed * deltaTime;
            cam_dir.dy += angle;
            cam_dir = normalize(cam_dir);
        }
        if (keystate[SDL_SCANCODE_DOWN]) {
            float angle = -rotate_speed * deltaTime;
            cam_dir.dy += angle;
            cam_dir = normalize(cam_dir);
        }

        view.set_pos(cam_pos);
        view.set_dir(cam_dir);

        // Update the raytracer view
        view.render();

        // Upload pixel buffer to texture
        SDL_UpdateTexture(texture, nullptr, view.get_data(), width * 3);

        // Clear renderer
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Copy raytracer texture
        SDL_RenderCopy(renderer, texture, nullptr, nullptr);

        // Render FPS text
        double meanDeltaTime = deltaTimeSum / deltaTimes.size();
        std::string fpsText = "FPS: " + std::to_string(static_cast<int>(fps)) + 
                                " - render time: " + std::to_string(static_cast<int>(deltaTime*1000)) + " ms" +
                                " - mean render time: " + std::to_string(static_cast<int>(meanDeltaTime*1000)) + " ms";
        SDL_Surface* textSurface = TTF_RenderText_Blended(font, fpsText.c_str(), fpsColor);
        SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
        SDL_Rect textRect = {10, 10, textSurface->w, textSurface->h};
        SDL_FreeSurface(textSurface);

        SDL_RenderCopy(renderer, textTexture, nullptr, &textRect);
        SDL_DestroyTexture(textTexture);

        // Present everything
        SDL_RenderPresent(renderer);

    }

    // ---- Cleanup ----
    TTF_CloseFont(font);
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();

    view.save_view();
}
#endif
