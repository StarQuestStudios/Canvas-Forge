#if defined(__APPLE__) && defined(CF_RENDERAPI_METAL)
#pragma once
#include "CFpch.hpp"
#include "renderer/interface/IRenderer.hpp"
#include "renderer/interface/IBuffer.hpp"
#define NS_NO_LIBCXX_SYMBOL_STUBS

namespace MTL {
  class Device;
  class SharedEvent;
}

namespace MTL4 {
  class CommandQueue;
  class CommandBuffer;
  class CommandAllocator;
  class ArgumentTable;
}

namespace CA {
  class MetalLayer;
  class MetalDrawable;
}

namespace CanvasForge::Engine {
  class MetalRenderer : public IRenderer {
  public:
    MetalRenderer();
    ~MetalRenderer() override;

    bool Init() override;
    void ShutDown() override;

    void SubmitFrame(ITexture* texture) override;

  private:
    MTL4::CommandQueue* m_CommandQueue;
    MTL4::CommandBuffer* m_CommandBuffer;
    MTL4::CommandAllocator* m_CommandAllocators[FRAME_IN_FLIGHT_COUNT];
    MTL4::ArgumentTable* m_ArgumentTables[FRAME_IN_FLIGHT_COUNT];
    MTL::SharedEvent* m_FrameEvent;
    CA::MetalLayer* m_MetalLayer;
    CA::MetalDrawable* m_Drawable;


    uint64_t m_CurrentFrame;
    Vector3 m_ClearColor;

    IBuffer* quadVertexBuffer;
    IBuffer* quadIndexBuffer;
  };
}
#endif