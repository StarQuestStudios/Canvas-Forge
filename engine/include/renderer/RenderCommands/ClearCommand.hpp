#pragma once
#include "CFpch.hpp"
#include "renderer/interface/IRenderCommand.hpp"

namespace CanvasForge::Engine {
  class ClearCommand : public IRenderCommand {
  public:
    ClearCommand() {
      m_Type = RenderCommandType::CLEAR;
      r = 0.0f;
      g = 0.0f;
      b = 0.0f;
      a = 1.0f;
    }

    ClearCommand(float _r, float _g, float _b) {
      m_Type = RenderCommandType::CLEAR;
      r = _r;
      g = _g;
      b = _b;
      a = 1.0f;
    }

    ClearCommand(float _r, float _g, float _b, float _a) {
      m_Type = RenderCommandType::CLEAR;
      r = _r;
      g = _g;
      b = _b;
      a = _a;
    }

    float r, g, b, a;
  };
}