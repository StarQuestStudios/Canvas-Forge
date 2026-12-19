#if defined(__APPLE__) && defined(CF_RENDERAPI_METAL)
#pragma once
#include "CFpch.hpp"
#include "renderer/interface/IBuffer.hpp"
#include <Metal/Metal.hpp>
#include <Foundation/Foundation.hpp>
#include <QuartzCore/QuartzCore.hpp>
#include "platform/OSX/OSXWindow.hpp"

namespace CanvasForge::Engine {
  class MetalBuffer : public IBuffer {
  public:
    MetalBuffer();
    MetalBuffer(MTL::Buffer* _buffer);
    ~MetalBuffer() override;

    MTL::Buffer* m_Buffer;
  };
}

#endif