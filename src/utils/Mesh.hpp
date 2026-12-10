#pragma once
#include <numbers>
#include <vector>
#include "Vector3.hpp"
#include "Matrix4.hpp"
#include "../../includes/Lin/src/lin.hpp"

constexpr float DEG2RAD = std::numbers::pi_v<float> / 180.f;
struct Edge{
  int a;
  int b;
};

struct Mesh {
    std::vector<Vec3> vertices;
    std::vector<Edge> edges;

    static Mesh Cube();
    static Mesh UtahTeapot();
    static Mesh Pyramid();
    static Mesh Sphere();
    static Mesh Torus();
    static Mesh Singularity();
};

struct Instance{
  Mesh* mesh;
  Mat4 xForm;

  static Mat4 setXForm(Vec3 scale, Vec3 pos, Vec3 rot){
    return Mat4::translate(pos.x, pos.y, pos.z) * Mat4::rotationZ(rot.z * DEG2RAD) * Mat4::rotationY(rot.y * DEG2RAD) * Mat4::rotationX(rot.x * DEG2RAD)* Mat4::scale(scale.x, scale.y, scale.z);
  }
};
