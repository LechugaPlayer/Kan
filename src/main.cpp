#include "../includes/Lin/src/lin.hpp"

#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "utils/Matrix4.hpp"
#include "utils/Mesh.hpp"
#include "utils/Vector3.hpp"
#include "utils/Vector4.hpp"

constexpr int WIDTH = 1600;
constexpr int HEIGHT = 1200;

bool writePPM(const char* path, const uint32_t* pixels) {
    FILE* file = std::fopen(path, "wb");
    if (file == nullptr) {
        return false;
    }

    std::fprintf(file, "P6\n%u %u\n255\n", WIDTH, HEIGHT);
    for (uint32_t y = 0; y < HEIGHT; y++) {
        for (uint32_t x = 0; x < WIDTH; x++) {
            uint32_t pixel = pixels[y * WIDTH + x];
            uint8_t r = (pixel >> 16) & 0xFF;
            uint8_t g = (pixel >> 8) & 0xFF;
            uint8_t b = (pixel >> 0) & 0xFF;

            std::fputc(r, file);
            std::fputc(g, file);
            std::fputc(b, file);
        }
    }

    std::fclose(file);
    return true;
}



    Mat4 makePerspective(float fovRadiands, float aspect, float znear, float zfar){
        // BUG: parameter is radians but main() passes 65.0f (degrees, unconverted),
        // so tanf(32.5 rad) ~= 1.88 instead of tanf(0.567) ~= 0.637 and the
        // effective FOV is ~124deg. FIX: pass fov * DEG2RAD at the call site.
        // (Also the parameter name is misspelled: fovRadiands -> fovRadians.)
        float f = 1.0f / tanf(fovRadiands / 2.0f);

        return {f/aspect,0,0,0,
                       0,f,0,0,
                       0,0,(zfar+znear)/(znear-zfar), (2*zfar*znear)/(znear-zfar),
                       0,0,1,0};
        // NOTE: z row is inconsistent with the w row. w' = +z (row3 below), i.e.
        // a +Z-forward setup, but the z coefficient kept the GL (w' = -z) sign.
        // ndc_z = A + B/z ~= -1.0004 - 0.2/z maps near->~-3.0 and far->~-1.0
        // (should be -1 -> +1). Harmless today (draw() only uses x/y), but it
        // breaks near/far clipping and any depth buffer.
        // FIX for +Z forward: use (zfar+znear)/(zfar-znear) for that coefficient
        // (the 2*zfar*znear/(znear-zfar) term is already correct).
    }
    
    
    
void draw(const Instance &inst, Mat4 view, Mat4 projection){
    
    Mat4 MVP = projection * view * inst.xForm;
    
    for (size_t i = 0; i < inst.mesh->edges.size(); i++) {
        Edge e = inst.mesh->edges[i];
        const Vec3& a = inst.mesh->vertices[e.a];
        const Vec3& b = inst.mesh->vertices[e.b];

        //Transform the vertices to clip space
        Vec4 clipA = MVP.transform({a.x, a.y, a.z, 1.0f});
        Vec4 clipB = MVP.transform({b.x, b.y, b.z, 1.0f});

        //TODO:Implement near-plane and far-plane clipping before the perspective
        //divide to avoid invalid results (division by zero or visual artifacts)
        if (clipA.w <= 0.0f || clipB.w <= 0.0f) {
            printf("Skipped\n");
            continue;
        }
        //Perspective divide to get NDC
        Vec3 ndcA = {clipA.x /clipA.w, clipA.y/clipA.w, clipA.z/clipA.w};
        Vec3 ndcB = {clipB.x /clipB.w, clipB.y/clipB.w, clipB.z/clipB.w};
        
        //Mapping to screen space
        float screenAx = (ndcA.x + 1.0f) * 0.5f * static_cast<float>(WIDTH);
        float screenAy = (1.0f - (ndcA.y + 1.0f) * 0.5f) * static_cast<float>(HEIGHT);
        float screenBx = (ndcB.x + 1.0f) * 0.5f * static_cast<float>(WIDTH);
        float screenBy = (1.0f - (ndcB.y + 1.0f) * 0.5f) * static_cast<float>(HEIGHT);

        lin::drawLine(static_cast<int>(screenAx), static_cast<int>(screenAy),
                      static_cast<int>(screenBx), static_cast<int>(screenBy),
                      lin::Black);
    }
}

    Mesh cube = Mesh::Cube();
    Mesh sing = Mesh::Singularity();
    Mesh toru = Mesh::Torus();
    Mesh sphe = Mesh::Sphere();
    Mesh pyra = Mesh::Pyramid();
    
std::vector<Instance> createInstances(){
    std::vector<Instance> instances;
    instances.reserve(5);
    //You can't tell apart which one is which, you may memorize it, but that's not good, maybe use methods?
    // using Mat4's static methods takes more time to type but is more explicit to read
    Instance cube1 = {&cube, Instance::setXForm({1,1,1}, { 120, 120,250}, {  0, 50, 10})};
    Instance sing1 = {&sing, Instance::setXForm({1,1,1}, {-120,-120,250}, { 45, 30, 30})};
    Instance toru1 = {&toru, Instance::setXForm({1,1,1}, { 120,-120,250}, { 45, 30, 30})};
    Instance sphe1 = {&sphe, Instance::setXForm({1,1,1}, {-120, 120,250}, { 90, 20, 40})};
    Instance pyra1 = {&pyra, Instance::setXForm({1,1,1}, {  0,    0,250}, {180, 10, 50})};

    instances.push_back(cube1);
    instances.push_back(sing1);
    instances.push_back(toru1);
    instances.push_back(sphe1);
    instances.push_back(pyra1);

    return instances;
}

int main() {
    uint32_t* pixels = (uint32_t*)std::malloc(WIDTH * HEIGHT * sizeof(uint32_t));
    lin::init(WIDTH, HEIGHT, pixels);
    lin::background(lin::White);
    
    float fov = 105.0f * DEG2RAD;
    float znear = 0.10f;
    float zfar = 500.0f;
    const float aspect = static_cast<float>(WIDTH) / static_cast<float>(HEIGHT);
    
    Mat4 projection = makePerspective(fov, aspect, znear, zfar);
    Mat4 view = Mat4::look_at({0,0,-10}, {1,1,1}, {0,1,0});
    //hopefully performs a RVO
    std::vector<Instance> instances = createInstances();
    
    for (Instance instance : instances) {
        draw(instance, view, projection);
    }
    
    writePPM("Test.ppm", pixels);
    std::free(pixels);
    return 0;
}
