#if defined(__APPLE__) && defined(CF_RENDERAPI_METAL)
#include "renderer/metal/MetalShader.hpp"
#define NS_PRIVATE_IMPLEMENTATION
#define CA_PRIVATE_IMPLEMENTATION
#define MTL_PRIVATE_IMPLEMENTATION
#include <Metal/Metal.hpp>
#include <Foundation/Foundation.hpp>
#include <QuartzCore/QuartzCore.hpp>
#include "platform/OSX/OSXWindow.hpp"

namespace CanvasForge::Engine {

  MetalShader::MetalShader() {

  }

  MetalShader::MetalShader(MTL4::LibraryFunctionDescriptor* _function) {
    m_Function = _function;
  }

  MetalShader::~MetalShader() {

  }
}
#endif