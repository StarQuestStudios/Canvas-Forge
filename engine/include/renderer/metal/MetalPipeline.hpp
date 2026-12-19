#if defined(__APPLE__) && defined(CF_RENDERAPI_METAL)
#pragma once
#include "CFpch.hpp"
#include "renderer/interface/IPipeline.hpp"
#include <Metal/Metal.hpp>
#include <Foundation/Foundation.hpp>
#include <QuartzCore/QuartzCore.hpp>
#include "platform/OSX/OSXWindow.hpp"

namespace CanvasForge::Engine {
  class MetalPipeline : public IPipeline {
  public:
    MetalPipeline();
    MetalPipeline(MTL::RenderPipelineState* _ps);
    ~MetalPipeline() override;

    MTL::RenderPipelineState* m_PipelineState;
  };
}

#endif