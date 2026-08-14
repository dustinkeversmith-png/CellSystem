#pragma once
#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/gl.h>

#include "render_types.hpp"
#include "camera.hpp"
#include <iostream>
#include <iomanip>

namespace RenderEngine {

class GLRenderer {
private:
    bool lighting_enabled_{true};
    bool wireframe_mode_{false};
    int total_frames_{0};
    size_t total_rendered_triangles_{0};

public:
    GLRenderer() = default;

    void init() {
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glShadeModel(GL_SMOOTH);
    }

    void beginFrame(const Camera3D& camera, int viewport_width = 1280, int viewport_height = 720) {
        glViewport(0, 0, viewport_width, viewport_height);
        glClearColor(0.08f, 0.09f, 0.12f, 1.0f); // Dark Slate background
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Upload Projection Matrix
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        Mat4 proj = camera.getProjectionMatrix();
        glLoadMatrixf(proj.m.data());

        // Upload ModelView Matrix
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        Mat4 view = camera.getViewMatrix();
        glLoadMatrixf(view.m.data());

        total_rendered_triangles_ = 0;
    }

    void renderMesh(const RenderMesh& mesh) {
        if (mesh.vertices.empty()) return;

        if (wireframe_mode_ || mesh.is_wireframe) {
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        } else {
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        }

        glBegin(GL_TRIANGLES);
        for (size_t i = 0; i < mesh.indices.size(); i += 3) {
            const auto& v0 = mesh.vertices[mesh.indices[i]];
            const auto& v1 = mesh.vertices[mesh.indices[i + 1]];
            const auto& v2 = mesh.vertices[mesh.indices[i + 2]];

            glColor4f(v0.r, v0.g, v0.b, v0.a);
            glNormal3f(v0.nx, v0.ny, v0.nz);
            glVertex3f(v0.x, v0.y, v0.z);

            glColor4f(v1.r, v1.g, v1.b, v1.a);
            glNormal3f(v1.nx, v1.ny, v1.nz);
            glVertex3f(v1.x, v1.y, v1.z);

            glColor4f(v2.r, v2.g, v2.b, v2.a);
            glNormal3f(v2.nx, v2.ny, v2.nz);
            glVertex3f(v2.x, v2.y, v2.z);
        }
        glEnd();

        total_rendered_triangles_ += mesh.getTriangleCount();
    }

    void endFrame() {
        total_frames_++;
    }

    void setWireframe(bool state) { wireframe_mode_ = state; }
    bool isWireframe() const { return wireframe_mode_; }
    size_t getLastFrameTriangles() const { return total_rendered_triangles_; }
    int getTotalFrames() const { return total_frames_; }
};

} // namespace RenderEngine
