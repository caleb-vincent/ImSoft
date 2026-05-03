#ifndef IMGUI_IMPL_SOFTRASTER_H
#define IMGUI_IMPL_SOFTRASTER_H

#include "../imgui.h"

// template<typename Position_t, typename Color_t>
// using SetPixelCallback_t = void(*)(Position_t const& x, Position_t const& y, const Color_t& c);

// template<typename Position_t, typename Color_t>
// using GetPixelCallback_t = Color_t(*)(Position_t const& x, Position_t const& y);

// template<typename Position_t>
// using GetWidthCallback_t = Position_t(*)();

// template<typename Position_t>
// using GetHeightCallback_t = Position_t(*)();

// using BeginFrameCallback_t =void(*)();
// using EndFrameCallback_t =void(*)();

// template<typename Position_t, typename Color_t>
// struct SoftRasterCallbacks
// {
//     SetPixelCallback_t<Position_t, Color_t> setPixel = nullptr;
//     GetPixelCallback_t<Position_t, Color_t> getPixel = nullptr;
//     GetWidthCallback_t<Position_t> width = nullptr;
//     GetHeightCallback_t<Position_t> height = nullptr;
//     BeginFrameCallback_t begin = nullptr;
//     EndFrameCallback_t end = nullptr;
// };


#include "../misc/softraster/softraster.h"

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
    CallBackImplementation::begin();
    renderDrawLists<Position_t, Color_t, CallBackImplementation>(draw_data);
    CallBackImplementation::end();
  }
};

#endif // IMGUI_IMPL_SOFTRASTER_H
