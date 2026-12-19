#if defined(__APPLE__) && defined(CF_RENDERAPI_METAL)
#include "renderer/metal/MetalPipeline.hpp"
#define NS_PRIVATE_IMPLEMENTATION
#define CA_PRIVATE_IMPLEMENTATION
#define MTL_PRIVATE_IMPLEMENTATION
#include <Metal/Metal.hpp>
#include <Foundation/Foundation.hpp>
#include <QuartzCore/QuartzCore.hpp>
#include "platform/OSX/OSXWindow.hpp"

namespace CanvasForge::Engine {

  MetalPipeline::MetalPipeline() {

  }

  MetalPipeline::MetalPipeline(MTL::RenderPipelineState* _ps) {
    m_PipelineState = _ps;
  }

  MetalPipeline::~MetalPipeline() {

  }
}
#endif