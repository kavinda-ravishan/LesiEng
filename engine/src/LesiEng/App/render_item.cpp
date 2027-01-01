#include <LesiEng/Utils/d3d_utils.hpp>
#include <LesiEng/App/render_item.hpp>

RenderItem::RenderItem(const UINT num_frame_resources)
: num_frames_dirty(num_frame_resources) {}

RenderItem::~RenderItem() {}
