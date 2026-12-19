#pragma once
#include "CFpch.hpp"
#include "IShader.hpp"
#include "IPipeline.hpp"
#include "IBuffer.hpp"

namespace CanvasForge::Engine {
  class IRenderDevice {
  public:
    IRenderDevice() {}
    virtual ~IRenderDevice() {}

    virtual bool Init() { return false; }

    virtual void* GetNativeDevice() { return nullptr; }

    virtual IShader* CreateShader(std::string _path, std::string _fName) { return nullptr; }

    virtual IPipeline* CreatePipeline(IShader* _vs, IShader* _fs) { return nullptr; }

    virtual IBuffer* CreateBuffer(void* _data, size_t _size, bool _dynamic) { return nullptr; }
  };
}