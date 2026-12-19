#pragma once
#include "CFpch.hpp"
#include "IRenderDevice.hpp"
#include "ITexture.hpp"
#include "IRenderCommand.hpp"

namespace CanvasForge::Engine {
  class IRenderer {
  public:
    IRenderer() {}
    virtual ~IRenderer() {}

    virtual bool Init() { return false; }
    virtual void ShutDown() {}

    virtual void Resize(int _width, int _height) {}

    void PushRenderCommand(std::unique_ptr<IRenderCommand> _command) {
      m_Commands.push_back(std::move(_command));
    }

    virtual void SubmitFrame(ITexture* texture) {}

    IRenderDevice* m_Device;
    std::vector<std::unique_ptr<IRenderCommand>> m_Commands;
  };
}