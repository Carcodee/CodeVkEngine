#version 450

#extension GL_GOOGLE_include_directive : require
#extension GL_EXT_nonuniform_qualifier : enable
#extension GL_EXT_scalar_block_layout :enable
#extension GL_EXT_debug_printf : enable

#include "../Utils/uRendering.glsl"
#include "../Utils/uStructs.glsl"
#include "../Utils/uMath.glsl"


layout(location = 0) in vec2 text_coord;

layout(location = 0) out vec4 out_color;

layout (set = 0, binding = 0, rgba8) uniform image2D slice_tex;

layout(set = 0, binding = 1, scalar) uniform properties{
    ivec2 sim_size;
}props;


void main() {
    vec2 uv = text_coord;
    uv.y = 1.0- uv.y;
    ivec2 sim_pos = ivec2(uv * vec2(props.sim_size.x, props.sim_size.y));
    ivec2 coord = ivec2(sim_pos);
    vec4 col = imageLoad(slice_tex, coord);
    out_color = col;

}