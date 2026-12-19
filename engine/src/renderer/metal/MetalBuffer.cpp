#if defined(__APPLE__) && defined(CF_RENDERAPI_METAL)
#include "renderer/metal/MetalBuffer.hpp"
#define NS_PRIVATE_IMPLEMENTATION
#define CA_PRIVATE_IMPLEMENTATION
#define MTL_PRIVATE_IMPLEMENTATION
#include <Metal/Metal.hpp>
#include <Foundation/Foundation.hpp>
#include <QuartzCore/QuartzCore.hpp>
#include "platform/OSX/OSXWindow.hpp"

namespace CanvasForge::Engine {

  MetalBuffer::MetalBuffer() {

  }

  MetalBuffer::MetalBuffer(MTL::Buffer* _buffer) {
    m_Buffer = _buffer;
  }

  MetalBuffer::~MetalBuffer() {

  }
}
#endif