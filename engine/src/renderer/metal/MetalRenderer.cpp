#if defined(__APPLE__) && defined(CF_RENDERAPI_METAL)
#define NS_PRIVATE_IMPLEMENTATION
#define CA_PRIVATE_IMPLEMENTATION
#define MTL_PRIVATE_IMPLEMENTATION
#include <Metal/Metal.hpp>
#include <Foundation/Foundation.hpp>
#include <QuartzCore/QuartzCore.hpp>
#include "platform/OSX/OSXWindow.hpp"
#include "renderer/metal/MetalRenderer.hpp"
#include "renderer/metal/MetalDevice.hpp"
#include "renderer/metal/MetalPipeline.hpp"
#include "renderer/metal/MetalBuffer.hpp"
#include "renderer/RenderCommands/ClearCommand.hpp"
#include "renderer/RenderCommands/SubmitPipeline.hpp"
#include "renderer/RenderCommands/DrawPrimitive.hpp"

namespace CanvasForge::Engine {

  Vector3 quadVertecies[4] = {
    Vector3(-0.5f, -0.5f, 0.0f),
    Vector3(0.5f, -0.5f, 0.0f),
    Vector3(0.5f, 0.5f, 0.0f),
    Vector3(-0.5f, 0.5f, 0.0f),
  };

  uint32_t quadIndecies[6] = {
    0, 1, 2,
    0, 2, 3
  };

  MetalRenderer::MetalRenderer() {

  }

  MetalRenderer::~MetalRenderer() {

  }

  bool MetalRenderer::Init() {
    Log::Message("Start Initilizing Metal4");
    
    m_CurrentFrame = 0;

    m_ClearColor = Vector3(0.0f, 0.0f, 0.0f);

    m_Device = new MetalRenderDevice();
    m_Device->Init();
    MTL::Device* metalDevice = (MTL::Device*) m_Device->GetNativeDevice();
    OSXWindow* window = (OSXWindow*) Engine::m_Window;
    m_MetalLayer = (CA::MetalLayer*) window->getMetalLayer();
    m_MetalLayer->setDevice(metalDevice);
    m_MetalLayer->setPixelFormat(MTL::PixelFormat::PixelFormatBGRA8Unorm_sRGB);
    m_MetalLayer->setFramebufferOnly(true);

    m_CommandBuffer = metalDevice->newCommandBuffer();
    if (m_CommandBuffer == nullptr) {
      Log::Throw("Cannot create the Command Buffer");
      return false;
    }

    m_CommandQueue = metalDevice->newMTL4CommandQueue();

    if (m_CommandQueue == nullptr) {
      Log::Throw("Cannot create the Command Queue");
      return false;
    }

    MTL4::ArgumentTableDescriptor* argumentDescriptor = MTL4::ArgumentTableDescriptor::alloc();
    argumentDescriptor->setMaxBufferBindCount(16);
    argumentDescriptor->setMaxTextureBindCount(16);

    for (int i = 0; i < FRAME_IN_FLIGHT_COUNT; i++) {
      m_CommandAllocators[i] = metalDevice->newCommandAllocator();
      m_ArgumentTables[i] = metalDevice->newArgumentTable(argumentDescriptor, nullptr);
    }

    argumentDescriptor->release();

    m_Drawable = m_MetalLayer->nextDrawable();

    if (m_Drawable == nullptr) {
      Log::Throw("Cannot get Drawable");
      return false;
    }

    m_FrameEvent = metalDevice->newSharedEvent();

    // Init Quad Buffers
    quadVertexBuffer = m_Device->CreateBuffer(quadVertecies, sizeof(quadVertecies), false);
    quadIndexBuffer = m_Device->CreateBuffer(quadIndecies, sizeof(quadIndecies), false);
    
    Log::Message("Metal4 Initilized!");
    return true;
  }

  void MetalRenderer::ShutDown() {

    for (int i = 0; i < FRAME_IN_FLIGHT_COUNT; i++) {

      if (m_ArgumentTables[i]) {
          m_ArgumentTables[i]->release();
          m_ArgumentTables[i] = nullptr;
      }

      if (m_CommandAllocators[i]) {
          m_CommandAllocators[i]->release();
          m_CommandAllocators[i] = nullptr;
      }
    }

    if (m_FrameEvent) {
        m_FrameEvent->release();
        m_FrameEvent = nullptr;
    }

    if (m_CommandQueue) {
        m_CommandQueue->release();
        m_CommandQueue = nullptr;
    }

    if (m_CommandBuffer) {
        m_CommandBuffer->release();
        m_CommandBuffer = nullptr;
    }

    if (quadVertexBuffer) {
        delete quadVertexBuffer;
        quadVertexBuffer = nullptr;
    }

    if (quadIndexBuffer) {
        delete quadIndexBuffer;
        quadIndexBuffer = nullptr;
    }

    delete m_Device;
    m_Device = nullptr;

  }

  void MetalRenderer::SubmitFrame(ITexture* _texture) {
    NS::AutoreleasePool* pool = NS::AutoreleasePool::alloc()->init();


    MTL4::CommandAllocator* cmdAllocator = nullptr;
    MTL4::ArgumentTable* argumentTable = nullptr;
    if (_texture == nullptr) {
      m_CurrentFrame++;

      uint32_t frameIndex = m_CurrentFrame % FRAME_IN_FLIGHT_COUNT;

      if (m_CurrentFrame > FRAME_IN_FLIGHT_COUNT) {
        uint64_t previousFrame = m_CurrentFrame - FRAME_IN_FLIGHT_COUNT;

        m_FrameEvent->waitUntilSignaledValue(previousFrame, 10000);
      }
      
      cmdAllocator = m_CommandAllocators[frameIndex];
      argumentTable = m_ArgumentTables[frameIndex];

      m_Drawable = m_MetalLayer->nextDrawable();
    }else {
      // TODO: Draw to Texture
    }

    cmdAllocator->reset();
    m_CommandBuffer->beginCommandBuffer(cmdAllocator);

    MTL4::RenderPassDescriptor* renderPassDescriptor = MTL4::RenderPassDescriptor::alloc()->init();
    MTL::RenderPassColorAttachmentDescriptor* colorAttachment = renderPassDescriptor->colorAttachments()->object(0);
    renderPassDescriptor->autorelease();

    if (_texture == nullptr) {
      colorAttachment->setTexture(m_Drawable->texture());
    }

    colorAttachment->setStoreAction(MTL::StoreActionStore);
    colorAttachment->setLoadAction(MTL::LoadActionClear);

    /* Executing Render Commands */
    for (int i = 0; i < m_Commands.size(); i++) {
      RenderCommandType type = m_Commands.at(i)->m_Type;
      switch (type) {
        case RenderCommandType::CLEAR: {
          auto cmd = dynamic_cast<ClearCommand*>(m_Commands.at(i).get());
          colorAttachment->setClearColor(MTL::ClearColor(cmd->r, cmd->g, cmd->b, cmd->a));
          break;
        }
        default: {
          break;
        }
      }
    }

    MTL4::RenderCommandEncoder* commandEncoder = m_CommandBuffer->renderCommandEncoder(renderPassDescriptor);
    commandEncoder->setCullMode(MTL::CullMode::CullModeFront);

    for (int i = 0; i < m_Commands.size(); i++) {
      RenderCommandType type = m_Commands.at(i)->m_Type;
      switch (type) {
        case RenderCommandType::CLEAR: {
          break;
        }
        case RenderCommandType::SUBMIT_PIPELINE: {
          auto sp = dynamic_cast<SubmitPipeline*>(m_Commands.at(i).get());
          MetalPipeline* pl = (MetalPipeline*) sp->m_Pipeline;
          commandEncoder->setRenderPipelineState(pl->m_PipelineState);
          break;
        }
        case RenderCommandType::DRAW_PRIMITIVES: {
          auto dp = dynamic_cast<DrawPrimitive*>(m_Commands.at(i).get());
          commandEncoder->drawPrimitives((MTL::PrimitiveType)dp->m_PrimitiveType, 0, dp->m_Vertecies);
          break;
        }
        case RenderCommandType::DRAW_QUAD: {
          MetalBuffer* vBuffer = (MetalBuffer*) quadVertexBuffer;
          MetalBuffer* iBuffer = (MetalBuffer*) quadIndexBuffer;

          argumentTable->setAddress(vBuffer->m_Buffer->gpuAddress(), 0);

          commandEncoder->setArgumentTable(argumentTable, MTL::RenderStageVertex);
          commandEncoder->drawIndexedPrimitives(MTL::PrimitiveTypeTriangle, 6, MTL::IndexType::IndexTypeUInt32, 
          iBuffer->m_Buffer->gpuAddress(), iBuffer->m_Buffer->length());
          break;
        }
        default: {
          Log::Warning("Render Command not Implemented in Metal4!");
          break;
        }
      }
    }

    commandEncoder->endEncoding();


    m_CommandBuffer->endCommandBuffer();

    if (_texture == nullptr) {
      m_CommandQueue->wait(m_Drawable);
      m_CommandQueue->commit(&m_CommandBuffer, 1);
      m_CommandQueue->signalDrawable(m_Drawable);
      m_CommandQueue->signalEvent(m_FrameEvent, m_CurrentFrame);
      m_Drawable->present();
    }

    pool->drain();
  }
}
#endif