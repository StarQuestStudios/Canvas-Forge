#include "PRpch.hpp"

namespace CFPCRuntime {
  class Runtime : public CanvasForge::Engine::Application {
  public:
    Runtime() {}

    ~Runtime() {}

    void Init() override {
      CanvasForge::Engine::IShader* vertexShader = CanvasForge::Engine::Engine::m_Renderer->m_Device->CreateShader("/Users/tareklaun/Documents/Canvas-Forge/Triangle.metallib", "vertex_main");
      CanvasForge::Engine::IShader* fragmentShader = CanvasForge::Engine::Engine::m_Renderer->m_Device->CreateShader("/Users/tareklaun/Documents/Canvas-Forge/Triangle.metallib", "fragment_main");

      pipeline = CanvasForge::Engine::Engine::m_Renderer->m_Device->CreatePipeline(vertexShader, fragmentShader);
    }

    void Update() override {

      // CanvasForge::Engine::Engine::m_Renderer->PushRenderCommand(
      //   std::make_unique<CanvasForge::Engine::ClearCommand>(CanvasForge::Engine::ClearCommand(0, 1, 0)));

      // CanvasForge::Engine::Engine::m_Renderer->PushRenderCommand(
      //   std::make_unique<CanvasForge::Engine::SubmitPipeline>(CanvasForge::Engine::SubmitPipeline(pipeline)));

      // CanvasForge::Engine::Engine::m_Renderer->PushRenderCommand(
      //   std::make_unique<CanvasForge::Engine::DrawQuad>(CanvasForge::Engine::DrawQuad()));

      // // Render to Screen
      CanvasForge::Engine::Engine::m_Renderer->SubmitFrame(nullptr);
    }

    void PhyUpdate() override {

    }

    void Shutdown() override {

    }

    CanvasForge::Engine::IPipeline* pipeline;
  };
}

int main() {
  return CanvasForge::Engine::Engine::Init(new CFPCRuntime::Runtime() ,"Canvas Forge [Metal4]", 800, 600, 
  CanvasForge::Engine::RenderMode::Windowed, CanvasForge::Engine::RenderAPI::Metal);
}