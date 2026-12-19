#pragma once
#include "CFpch.hpp"
#include "IRenderDevice.hpp"

namespace CanvasForge::Engine {
  class ITexture {
  public:
    ITexture() {}
    virtual ~ITexture() {}

    virtual void Init(void* _data, uint32_t _width, uint32_t _height, bool _public) {}
  };
}