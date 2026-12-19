#pragma once
#include "CFpch.hpp"
#include "renderer/interface/IRenderCommand.hpp"

namespace CanvasForge::Engine {
  class SubmitPipeline : public IRenderCommand {
  public:
    SubmitPipeline() {
      m_Type = RenderCommandType::SUBMIT_PIPELINE;
      m_Pipeline = nullptr;
    }

    SubmitPipeline(IPipeline* _pipeline) {
      m_Type = RenderCommandType::SUBMIT_PIPELINE;
      m_Pipeline = _pipeline;
    }

    IPipeline* m_Pipeline;
  };
}