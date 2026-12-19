#if defined(__APPLE__) && defined(CF_RENDERAPI_METAL)
#pragma once
#include "CFpch.hpp"
#include "renderer/interface/IRenderDevice.hpp"
#include <Metal/Metal.hpp>
#include <Foundation/Foundation.hpp>
#include <QuartzCore/QuartzCore.hpp>
#include "platform/OSX/OSXWindow.hpp"

namespace CanvasForge::Engine {
  class MetalRenderDevice : public IRenderDevice {
  public:
    MetalRenderDevice();

    ~MetalRenderDevice() override;

    bool Init() override;

    void* GetNativeDevice() override;

    IShader* CreateShader(std::string _path, std::string _fName) override;

    IPipeline* CreatePipeline(IShader* _vs, IShader* _fs) override;

    IBuffer* CreateBuffer(void* _data, size_t _size, bool _dynamic) override;
    
  private:
    MTL::Device* m_device;
  };
}
#endif