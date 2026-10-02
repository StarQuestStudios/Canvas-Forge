#pragma once
#include "CFpch.hpp"

namespace CanvasForge::Engine {
  struct Vector2 {

    Vector2() {
      x = 0.0f;
      y = 0.0f;
    }

    Vector2(float _x, float _y) {
      x = _x;
      y = _y;
    }

    bool operator==(const Vector2& _other) const {
      return (x == _other.x && y == _other.y);
    }

    Vector2 operator+(const Vector2& _other) const {
      return Vector2(x + _other.x, y + _other.y);
    }

    Vector2 operator-(const Vector2& _other) const {
      return Vector2(x - _other.x, y - _other.y);
    }

    Vector2 operator*(const Vector2& _other) const {
      return Vector2(x * _other.x, y * _other.y);
    }

    float x, y;
  };

  struct Vector3 {

    Vector3() {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }

    Vector3(float _x, float _y, float _z) {
      x = _x;
      y = _y;
      z = _z;
    }

    bool operator==(const Vector3& _other) const {
      return (x == _other.x && y == _other.y && z == _other.z);
    }

    Vector3 operator+(const Vector3& _other) const {
      return Vector3(x + _other.x, y + _other.y, z + _other.z);
    }

    Vector3 operator-(const Vector3& _other) const {
      return Vector3(x - _other.x, y - _other.y, z - _other.z);
    }

    Vector3 operator*(const Vector3& _other) const {
      return Vector3(x * _other.x, y * _other.y, z * _other.z);
    }

    float x, y, z;
  };

  struct Vector4 {

    Vector4() {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
      w = 0.0f;
    }

    Vector4(float _x, float _y, float _z, float _w) {
      x = _x;
      y = _y;
      z = _z;
      w = _w;
    }

    bool operator==(const Vector4& _other) const {
      return (x == _other.x && y == _other.y && z == _other.z && w == _other.w);
    }

    Vector4 operator+(const Vector4& _other) const {
      return Vector4(x + _other.x, y + _other.y, z + _other.z, w + _other.w);
    }

    Vector4 operator-(const Vector4& _other) const {
      return Vector4(x - _other.x, y - _other.y, z - _other.z, w - _other.w);
    }

    Vector4 operator*(const Vector4& _other) const {
      return Vector4(x * _other.x, y * _other.y, z * _other.z, w * _other.w);
    }

    float x, y, z, w;
  };
}