#include <metal_stdlib>
using namespace metal;

struct QuadVertex {
  packed_float3 position;
};

struct VertexOut {
  float4 position [[position]];
};

vertex VertexOut vertex_main(
    uint id [[vertex_id]],
    const device QuadVertex* vertices [[buffer(0)]]) {
  const QuadVertex v = vertices[id];

  VertexOut out;
  out.position = float4(v.position, 1.0);
  return out;
}

fragment float4 fragment_main(VertexOut in [[stage_in]]) {
  return float4(1.0, 0.0, 0.0, 1.0);
}