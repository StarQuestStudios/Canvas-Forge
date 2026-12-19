#pragma once
#include "CFpch.hpp"
#include "IRenderDevice.hpp"

namespace CanvasForge::Engine {
  enum class RenderCommandType {
    NONE,
    CLEAR,
    SUBMIT_PIPELINE,
    DRAW_PRIMITIVES,
    DRAW_QUAD,
  };

  class IRenderCommand {
  public:
    IRenderCommand() {}
    virtual ~IRenderCommand() {}

    RenderCommandType m_Type;
  };
}