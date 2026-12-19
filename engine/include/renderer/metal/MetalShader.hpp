#if defined(__APPLE__) && defined(CF_RENDERAPI_METAL)
#pragma once
#include "CFpch.hpp"
#include "renderer/interface/IShader.hpp"
#include <Metal/Metal.hpp>
#include <Foundation/Foundation.hpp>
#include <QuartzCore/QuartzCore.hpp>
#include "platform/OSX/OSXWindow.hpp"

namespace CanvasForge::Engine {
  class MetalShader : public IShader {
  public:
    MetalShader();
    MetalShader(MTL4::LibraryFunctionDescriptor* _function);
    ~MetalShader() override;

    MTL4::LibraryFunctionDescriptor* m_Function;
  };
}

#endif