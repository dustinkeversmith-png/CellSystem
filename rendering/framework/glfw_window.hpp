#pragma once

#include <iostream>
#include <string>
#include <functional>
#include <algorithm>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/gl.h>

#if __has_include(<GLFW/glfw3.h>)
#include <GLFW/glfw3.h>
#define HAS_GLFW_AVAILABLE 1
#else
#define HAS_GLFW_AVAILABLE 0
#endif

#include "camera.hpp"
#include "gl_renderer.hpp"

namespace RenderEngine {

/**
 * @brief Interactive GLFW Window Application Framework for real-time 3D cellular visualization.
 * Handles window creation, OpenGL context binding, 60 FPS main loop, and mouse/keyboard navigation.
 */
class GLFWWindowApp {
private:
    std::string title_{"CellSystem 3D Visualization Viewer"};
    int width_{1280};
    int height_{720};
    bool is_initialized_{false};
    bool headless_mode_{false};

    Camera3D camera_{};
    GLRenderer renderer_{};

#if HAS_GLFW_AVAILABLE
    GLFWwindow* window_{nullptr};
#else
    void* window_{nullptr};
#endif

    // Mouse Interaction State
    double last_mouse_x_{0.0};
    double last_mouse_y_{0.0};
    bool left_mouse_down_{false};
    bool right_mouse_down_{false};

public:
    GLFWWindowApp(const std::string& window_title = "CellSystem 3D Viewer", int w = 1280, int h = 720)
        : title_(window_title), width_(w), height_(h) {
        camera_.setAspectRatio(static_cast<float>(width_) / static_cast<float>(height_));
    }

    ~GLFWWindowApp() {
        shutdown();
    }

    /**
     * @brief Initializes GLFW window and OpenGL context
     */
    bool init() {
#if HAS_GLFW_AVAILABLE
        if (!glfwInit()) {
            std::cout << "[GLFW] Note: GLFW initialization failed or display unavailable. Falling back to software headless mode.\n";
            headless_mode_ = true;
            renderer_.init();
            is_initialized_ = true;
            return true;
        }

        // Set OpenGL version hints (Compatibility Profile for immediate / fixed pipeline & shaders)
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
        glfwWindowHint(GLFW_SAMPLES, 4); // 4x MSAA antialiasing

        window_ = glfwCreateWindow(width_, height_, title_.c_str(), nullptr, nullptr);
        if (!window_) {
            std::cout << "[GLFW] Window creation failed. Falling back to software headless mode.\n";
            glfwTerminate();
            headless_mode_ = true;
            renderer_.init();
            is_initialized_ = true;
            return true;
        }

        glfwMakeContextCurrent(window_);
        glfwSwapInterval(1); // Enable V-Sync (60 FPS)

        // Store this pointer in GLFW window user pointer for callbacks
        glfwSetWindowUserPointer(window_, this);

        // Register GLFW Callbacks
        glfwSetCursorPosCallback(window_, [](GLFWwindow* win, double xpos, double ypos) {
            auto* app = static_cast<GLFWWindowApp*>(glfwGetWindowUserPointer(win));
            if (app) app->onMouseMove(xpos, ypos);
        });

        glfwSetMouseButtonCallback(window_, [](GLFWwindow* win, int button, int action, int mods) {
            auto* app = static_cast<GLFWWindowApp*>(glfwGetWindowUserPointer(win));
            if (app) app->onMouseButton(button, action, mods);
        });

        glfwSetScrollCallback(window_, [](GLFWwindow* win, double xoffset, double yoffset) {
            auto* app = static_cast<GLFWWindowApp*>(glfwGetWindowUserPointer(win));
            if (app) app->onMouseScroll(xoffset, yoffset);
        });

        glfwSetKeyCallback(window_, [](GLFWwindow* win, int key, int scancode, int action, int mods) {
            auto* app = static_cast<GLFWWindowApp*>(glfwGetWindowUserPointer(win));
            if (app) app->onKeyPress(key, scancode, action, mods);
        });

        glfwSetFramebufferSizeCallback(window_, [](GLFWwindow* win, int w, int h) {
            auto* app = static_cast<GLFWWindowApp*>(glfwGetWindowUserPointer(win));
            if (app && h > 0) {
                app->width_ = w;
                app->height_ = h;
                app->camera_.setAspectRatio(static_cast<float>(w) / static_cast<float>(h));
            }
        });

        renderer_.init();
        is_initialized_ = true;
        std::cout << "[GLFW] Successfully created OpenGL window (" << width_ << "x" << height_ << "): '" << title_ << "'\n";
        printControls();
        return true;
#else
        std::cout << "[GLFW Framework] Built in standalone compatibility mode (Ready for GLFW / vcpkg link).\n";
        headless_mode_ = true;
        renderer_.init();
        is_initialized_ = true;
        return true;
#endif
    }

    /**
     * @brief Main interactive rendering loop
     * @param render_callback User function invoked every frame to submit RenderMeshes
     * @param max_headless_frames In headless mode, renders this number of frames before completing
     */
    void run(std::function<void(GLRenderer&, Camera3D&)> render_callback, int max_headless_frames = 1) {
        if (!is_initialized_) {
            init();
        }

#if HAS_GLFW_AVAILABLE
        if (!headless_mode_ && window_) {
            auto last_time = std::chrono::high_resolution_clock::now();

            while (!glfwWindowShouldClose(window_)) {
                auto current_time = std::chrono::high_resolution_clock::now();
                float delta_time = std::chrono::duration<float>(current_time - last_time).count();
                last_time = current_time;

                // Process input events
                glfwPollEvents();

                // Begin frame
                renderer_.beginFrame(camera_, width_, height_);

                // Render user scene
                if (render_callback) {
                    render_callback(renderer_, camera_);
                }

                // End frame and swap front/back buffers
                renderer_.endFrame();
                glfwSwapBuffers(window_);
            }
            return;
        }
#endif

        // Headless execution mode
        for (int frame = 0; frame < max_headless_frames; ++frame) {
            renderer_.beginFrame(camera_, width_, height_);
            if (render_callback) {
                render_callback(renderer_, camera_);
            }
            renderer_.endFrame();
        }
    }

    void shutdown() {
#if HAS_GLFW_AVAILABLE
        if (window_) {
            glfwDestroyWindow(window_);
            window_ = nullptr;
            glfwTerminate();
        }
#endif
        is_initialized_ = false;
    }

    void printControls() const {
        std::cout << "\n========================================================================\n";
        std::cout << "  INTERACTIVE 3D VIEWER CONTROLS:\n";
        std::cout << "  - Left Mouse Drag:      Orbit Camera (Rotate 3D View)\n";
        std::cout << "  - Right Mouse Drag:     Pan Camera (Translate Screen-Space)\n";
        std::cout << "  - Mouse Scroll Wheel:   Zoom In / Out\n";
        std::cout << "  - Key '1':              Camera Preset -> Isometric Overview\n";
        std::cout << "  - Key '2':              Camera Preset -> Apical Stereocilia Close-Up\n";
        std::cout << "  - Key '3':              Camera Preset -> Internal Nucleus Focus\n";
        std::cout << "  - Key '4':              Camera Preset -> Top-Down UV Grid View\n";
        std::cout << "  - Key '5':              Camera Preset -> Basal Synaptic Zone\n";
        std::cout << "  - Key 'W':              Toggle Wireframe / Solid Shading Mode\n";
        std::cout << "  - Key 'R':              Reset Camera to Default\n";
        std::cout << "  - Key 'ESC':            Exit Viewer\n";
        std::cout << "========================================================================\n\n";
    }

    // Input Event Handlers
    void onMouseMove(double xpos, double ypos) {
        double dx = xpos - last_mouse_x_;
        double dy = ypos - last_mouse_y_;

        if (left_mouse_down_) {
            camera_.orbit(static_cast<float>(dx) * 0.4f, static_cast<float>(-dy) * 0.4f);
        } else if (right_mouse_down_) {
            camera_.pan(static_cast<float>(-dx) * 0.05f, static_cast<float>(dy) * 0.05f);
        }

        last_mouse_x_ = xpos;
        last_mouse_y_ = ypos;
    }

    void onMouseButton(int button, int action, int mods) {
#if HAS_GLFW_AVAILABLE
        if (button == GLFW_MOUSE_BUTTON_LEFT) {
            left_mouse_down_ = (action == GLFW_PRESS);
        } else if (button == GLFW_MOUSE_BUTTON_RIGHT) {
            right_mouse_down_ = (action == GLFW_PRESS);
        }
#endif
    }

    void onMouseScroll(double xoffset, double yoffset) {
        camera_.zoom(static_cast<float>(-yoffset) * 2.5f);
    }

    void onKeyPress(int key, int scancode, int action, int mods) {
#if HAS_GLFW_AVAILABLE
        if (action == GLFW_PRESS) {
            switch (key) {
                case GLFW_KEY_ESCAPE:
                    if (window_) glfwSetWindowShouldClose(window_, GLFW_TRUE);
                    break;
                case GLFW_KEY_1:
                    camera_.applyPreset(Camera3D::PresetView::Isometric);
                    std::cout << ">> Camera switched to [Isometric Overview]\n";
                    break;
                case GLFW_KEY_2:
                    camera_.applyPreset(Camera3D::PresetView::ApicalCloseUp);
                    std::cout << ">> Camera switched to [Apical Stereocilia Close-Up]\n";
                    break;
                case GLFW_KEY_3:
                    camera_.applyPreset(Camera3D::PresetView::NucleusFocus);
                    std::cout << ">> Camera switched to [Internal Nucleus Focus]\n";
                    break;
                case GLFW_KEY_4:
                    camera_.applyPreset(Camera3D::PresetView::TopDownUV);
                    std::cout << ">> Camera switched to [Top-Down UV Grid View]\n";
                    break;
                case GLFW_KEY_5:
                    camera_.applyPreset(Camera3D::PresetView::SynapseBase);
                    std::cout << ">> Camera switched to [Basal Synaptic Zone]\n";
                    break;
                case GLFW_KEY_W:
                    renderer_.setWireframe(!renderer_.isWireframe());
                    std::cout << ">> Wireframe Mode: " << (renderer_.isWireframe() ? "ON" : "OFF") << "\n";
                    break;
                case GLFW_KEY_R:
                    camera_.applyPreset(Camera3D::PresetView::Isometric);
                    std::cout << ">> Camera Reset\n";
                    break;
            }
        }
#endif
    }

    Camera3D& getCamera() { return camera_; }
    GLRenderer& getRenderer() { return renderer_; }
    bool isHeadless() const { return headless_mode_; }
};

} // namespace RenderEngine
