#ifndef IMGUI_IMPL_SOFTRASTER_H
#define IMGUI_IMPL_SOFTRASTER_H

#include "../imgui.h"
#include "../misc/softraster/softraster.h"


//! Position_t is the type used for screen coordinates
//! Color_t is the type used for internal raster color representation
//!   DearImGui uses 32-bit RGBA for colors, but different types can be used for time/memory savings during rasterization
//! CallBackImplementation ia the class providing the static callback methods (these methods need not use the same color representation as Color_t)
template<typename Position_t, typename Color_t, typename CallBackImplementation>
class ImGui_ImplSoftraster
{
public:  
  void NewFrame()
  {
    ImGuiIO& io = ImGui::GetIO();       
    io.DisplaySize.x = CallBackImplementation::width();
    io.DisplaySize.y = CallBackImplementation::height();

  }

  void RenderDrawData(ImDrawData* draw_data)
  {
    renderDrawLists<CallBackImplementation, Position_t, Color_t>(draw_data);
  }
};

#endif // IMGUI_IMPL_SOFTRASTER_H
