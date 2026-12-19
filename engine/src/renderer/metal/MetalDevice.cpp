#if defined(__APPLE__) && defined(CF_RENDERAPI_METAL)
#include "renderer/metal/MetalDevice.hpp"
#define NS_PRIVATE_IMPLEMENTATION
#define CA_PRIVATE_IMPLEMENTATION
#define MTL_PRIVATE_IMPLEMENTATION
#include <Metal/Metal.hpp>
#include <Foundation/Foundation.hpp>
#include <QuartzCore/QuartzCore.hpp>
#include "platform/OSX/OSXWindow.hpp"
#include "renderer/metal/MetalShader.hpp"
#include "renderer/metal/MetalPipeline.hpp"
#include "renderer/metal/MetalBuffer.hpp"

namespace CanvasForge::Engine {

  MetalRenderDevice::MetalRenderDevice() {

  }

  MetalRenderDevice::~MetalRenderDevice() {

  }

  bool MetalRenderDevice::Init() {
    m_device = MTL::CreateSystemDefaultDevice();
    if (m_device == nullptr) {
      Log::Throw("Cannot get Metal Device!");
      return false;
    }
    return true;
  }

  void* MetalRenderDevice::GetNativeDevice() {
    return m_device;
  }

  IShader* MetalRenderDevice::CreateShader(std::string _path, std::string _fName) {
    if (m_device == nullptr) {
      Log::Error("[Metal4] Try to load Shader befor Renderer is Inizilized!");
    }

    NS::Error* error = nullptr;

    NS::URL* url = NS::URL::fileURLWithPath(NS::String::string(_path.c_str(), NS::UTF8StringEncoding));

    MTL::Library* lib = m_device->newLibrary(url, &error);

    MTL4::LibraryFunctionDescriptor* _sh = MTL4::LibraryFunctionDescriptor::alloc()->init();

    _sh->setLibrary(lib);
    _sh->setName(NS::String::string(_fName.c_str(), NS::UTF8StringEncoding));

    if (_sh == nullptr) {
      Log::Error("Cannot create Shader");
      return nullptr;
    }
    
    return new MetalShader(_sh);
  }

  IPipeline* MetalRenderDevice::CreatePipeline(IShader* _vs, IShader* _fs) {
    MetalShader* vs = (MetalShader*) _vs;
    MetalShader* fs = (MetalShader*) _fs;
    MTL4::RenderPipelineDescriptor* desc = MTL4::RenderPipelineDescriptor::alloc()->init();
    desc->colorAttachments()->object(0)->setPixelFormat(MTL::PixelFormatBGRA8Unorm_sRGB);
    desc->setVertexFunctionDescriptor(vs->m_Function);
    desc->setFragmentFunctionDescriptor(fs->m_Function);

    MTL4::Compiler* compiler;

    auto* compiler_desc = MTL4::CompilerDescriptor::alloc()->init();
    compiler = m_device->newCompiler( compiler_desc, nullptr );
    compiler_desc->release();

    MTL::RenderPipelineState* ps = compiler->newRenderPipelineState(desc, (MTL4::CompilerTaskOptions*)nullptr, (NS::Error**)nullptr );

    compiler->release();

    return new MetalPipeline(ps);
  }

  IBuffer* MetalRenderDevice::CreateBuffer(void* _data, size_t _size, bool _dynamic) {
    if (m_device == nullptr) {
      Log::Throw("Metal not Initilized while Creating Buffer!");
      return nullptr;
    }
    MTL::ResourceOptions options;
    if (_dynamic) {
      options = MTL::ResourceStorageModeShared;
    } else {
      options = MTL::ResourceStorageModePrivate;
    }
    return new MetalBuffer(m_device->newBuffer(_data, _size, options));
  }
}
#endif