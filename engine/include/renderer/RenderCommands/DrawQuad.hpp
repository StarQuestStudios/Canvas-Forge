#pragma once
#include "CFpch.hpp"
#include "renderer/interface/IRenderCommand.hpp"

namespace CanvasForge::Engine {
  class DrawQuad : public IRenderCommand {
  public:
    DrawQuad() {
      m_Type = RenderCommandType::DRAW_QUAD;
      m_Pipeline = nullptr;
    }

    IPipeline* m_Pipeline;
  };
}