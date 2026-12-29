// ==================== Method 1 (using args) ====================
// cbuffer cb_per_object : register(b0) {
//   float4x4 g_world_view_proj; 
// };

// void VS(
//     in float3 i_pos_l : POSITION, 
//     in float4 i_color : COLOR, 
//     out float4 o_pos_h : SV_POSITION,
//     out float4 o_color : COLOR)
// {
//   // Transform to homogeneous clip space.
//   o_pos_h = mul(float4(i_pos_l, 1.0f), g_world_view_proj);
//   // Just pass vertex color into the pixel shader.
//   o_color = i_color;
// }

// float4 PS(float4 pos_h : SV_POSITION, float4 color : COLOR) : SV_Target {
//   return color;
// }

// ==================== Method 2 (using structures) ====================
cbuffer cb_per_object : register(b0) {
  float4x4 g_world;
};

cbuffer cb_pass : register(b1) {
  float4x4 g_view_proj;
};

struct VertexIn {
  float3 pos_l: POSITION;
  float4 color: COLOR;
};

struct VertexOut {
  float4 pos_h: SV_POSITION;
  float4 color: COLOR;
};

VertexOut VS(VertexIn vin) {
  VertexOut vout;
  // Transform to homogeneous clip space.
  float4 pos_w = mul(float4(vin.pos_l, 1.0f), g_world);
  vout.pos_h = mul(pos_w, g_view_proj);
  // Just pass vertex color into the pixel shader.
  vout.color = vin.color;
  return vout;
}

float4 PS(VertexOut pin) : SV_Target {
  return pin.color;
}
