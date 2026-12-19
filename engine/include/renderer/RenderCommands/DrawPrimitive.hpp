#pragma once
#include "CFpch.hpp"
#include "renderer/interface/IRenderCommand.hpp"

namespace CanvasForge::Engine {

  enum class PrimitiveType {
    POINT = 0,
    LINE = 1,
    LINESTRIP = 2,
    TRIANGLE = 3,
    TRIANGLESTRIP = 4
  };
  
  class DrawPrimitive : public IRenderCommand {
  public:
    DrawPrimitive() {
      m_Type = RenderCommandType::DRAW_PRIMITIVES;
    }

    DrawPrimitive(PrimitiveType _pType, uint32_t _vertecies) {
      m_Type = RenderCommandType::DRAW_PRIMITIVES;
      m_PrimitiveType = _pType;
      m_Vertecies = _vertecies;
    }

    PrimitiveType m_PrimitiveType;
    uint32_t m_Vertecies;
  };
}