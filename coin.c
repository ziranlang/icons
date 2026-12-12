#include "size.h"

static const char outline[] =
    "M12 2 A10 10 0 0 1 12 22 A10 10 0 0 1 12 2 "
    "M12.707 8.46484 A1 1 0 0 0 11.293 8.46484 L8.46484 11.293 "
    "A1 1 0 0 0 8.46484 12.707 L11.293 15.5352 "
    "A1 1 0 0 0 12.707 15.5352 L15.5352 12.707 "
    "A1 1 0 0 0 15.5352 11.293 L12.707 8.46484";

zx_value zx_icons_coin(zx_value props) {
  if (!u_is_object(props)) {
    zxv_throw(zxv_string("icons.Coin requires props"));
  }
  zx_value label = u_get(props, "label");
  zx_value path = u_node("path", "", zxv_undefined());
  u_attr(path, "d", zxv_string(outline));
  u_attr(path, "fill", zxv_string("currentColor"));
  zx_value node = u_node("svg", "", path);
  u_attr(node, "width", size(props));
  u_attr(node, "height", size(props));
  u_attr(node, "viewBox", zxv_string("0 0 24 24"));
  u_attr(node, "className", u_get(props, "className"));
  u_attr(node, "role", zxv_truth(label) ? zxv_string("img") : zxv_undefined());
  u_attr(node, "aria-label", zxv_truth(label) ? label : zxv_undefined());
  u_attr(node, "aria-hidden", zxv_truth(label) ? zxv_undefined() : zxv_boolean(1));
  return node;
}
