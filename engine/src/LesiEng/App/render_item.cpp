#include <LesiEng/Utils/d3d_utils.hpp>
#include <LesiEng/App/render_item.hpp>

RenderItem::RenderItem() {}
RenderItem::~RenderItem() {}

const lesi_d3d_utils::SubmeshGeometry &RenderItem::GetSubmesh() const {
    return geo->draw_args.at(submesh_name);
}
