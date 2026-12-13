#include "size.h"

/* Construct guest rows directly. A C struct table would first have to be
 * materialized field by field in portable C memory, then read back out. */
static void append_icon(zx_value rows, zx_value image, int id, zx_value name, int x,
                        int y) {
  zx_value row = zxv_object();
  u_number(row, "id", id);
  u_set(row, "name", name);
  u_set(row, "image", image);
  u_number(row, "x", x);
  u_number(row, "y", y);
  u_number(row, "width", 64);
  u_number(row, "height", 64);
  u_push(rows, row);
}

/* Pass catalog names as ZX literals. They never need C byte storage. */
#define add_icon(rows, image, id, name, x, y)                                          \
  append_icon(rows, image, id, zxv_string(name), x, y)

/* Released catalog IDs and atlas crops stay stable across frontends. */
zx_value zx_icons_catalog(zx_value image) {
  zx_value rows = zxv_array();
  add_icon(rows, image, 1, "activity", 0, 0);
  add_icon(rows, image, 2, "amen", 64, 0);
  add_icon(rows, image, 3, "backward", 128, 0);
  add_icon(rows, image, 4, "c", 192, 0);
  add_icon(rows, image, 5, "calendar", 256, 0);
  add_icon(rows, image, 6, "check", 320, 0);
  add_icon(rows, image, 7, "edit", 384, 0);
  add_icon(rows, image, 8, "eye", 448, 0);
  add_icon(rows, image, 9, "eye_off", 0, 64);
  add_icon(rows, image, 10, "fingerprint", 64, 64);
  add_icon(rows, image, 11, "forward", 128, 64);
  add_icon(rows, image, 12, "gear", 192, 64);
  add_icon(rows, image, 13, "globe", 256, 64);
  add_icon(rows, image, 14, "home", 320, 64);
  add_icon(rows, image, 15, "jupiter", 384, 64);
  add_icon(rows, image, 21, "left", 448, 64);
  add_icon(rows, image, 22, "lightoff", 0, 128);
  add_icon(rows, image, 23, "lighton", 64, 128);
  add_icon(rows, image, 24, "link", 128, 128);
  add_icon(rows, image, 25, "manual", 192, 128);
  add_icon(rows, image, 26, "mars", 256, 128);
  add_icon(rows, image, 27, "mercury", 320, 128);
  add_icon(rows, image, 28, "moon", 384, 128);
  add_icon(rows, image, 29, "music", 448, 128);
  add_icon(rows, image, 30, "mute", 0, 192);
  add_icon(rows, image, 31, "nav_habits", 128, 448);
  add_icon(rows, image, 32, "nav_list", 64, 448);
  add_icon(rows, image, 33, "nav_practice", 192, 448);
  add_icon(rows, image, 34, "nav_settings", 256, 448);
  add_icon(rows, image, 35, "pause", 64, 192);
  add_icon(rows, image, 39, "pencil", 128, 192);
  add_icon(rows, image, 40, "pet", 192, 192);
  add_icon(rows, image, 89, "play", 256, 192);
  add_icon(rows, image, 90, "plus", 320, 192);
  add_icon(rows, image, 91, "profile", 384, 192);
  add_icon(rows, image, 94, "return", 448, 192);
  add_icon(rows, image, 95, "right", 0, 256);
  add_icon(rows, image, 96, "rocket", 64, 256);
  add_icon(rows, image, 97, "routine", 128, 256);
  add_icon(rows, image, 98, "saturn", 192, 256);
  add_icon(rows, image, 99, "save", 256, 256);
  add_icon(rows, image, 100, "sound", 320, 256);
  add_icon(rows, image, 101, "sound0", 384, 256);
  add_icon(rows, image, 102, "sound1", 448, 256);
  add_icon(rows, image, 103, "sound2", 0, 320);
  add_icon(rows, image, 104, "sound3", 64, 320);
  add_icon(rows, image, 105, "stack", 128, 320);
  add_icon(rows, image, 106, "stat", 192, 320);
  add_icon(rows, image, 107, "sun", 256, 320);
  add_icon(rows, image, 108, "text", 320, 320);
  add_icon(rows, image, 113, "timeline", 384, 320);
  add_icon(rows, image, 114, "todos", 448, 320);
  add_icon(rows, image, 115, "trash", 0, 384);
  add_icon(rows, image, 116, "venus", 64, 384);
  add_icon(rows, image, 117, "warning", 0, 448);
  add_icon(rows, image, 118, "weekly", 128, 384);
  add_icon(rows, image, 119, "workbook/clear_formatting", 192, 384);
  add_icon(rows, image, 120, "workbook/fill_color", 256, 384);
  add_icon(rows, image, 121, "workbook/text_color", 320, 384);
  add_icon(rows, image, 122, "wrench", 384, 384);
  add_icon(rows, image, 123, "x", 448, 384);
  add_icon(rows, image, 127, "expand", 320, 448);
  return rows;
}

/* Search the exported guest array, preserving its identity and mutations. */
static zx_value find(zx_value rows, zx_value key, zx_value field) {
  for (size_t i = 0; i < zxv_length(rows); i++) {
    zx_value row = u_at(rows, i);
    if (zxv_equal(zxv_get(row, field), key)) {
      return row;
    }
  }
  return zxv_undefined();
}

zx_value zx_icons_by_id(zx_value rows, zx_value id) {
  if (!zxv_is_array(rows)) {
    zxv_throw(zxv_string("icons.icon requires a catalog and ID"));
  }
  return find(rows, id, zxv_string("id"));
}

zx_value zx_icons_by_name(zx_value rows, zx_value name) {
  if (!zxv_is_array(rows)) {
    zxv_throw(zxv_string("icons.iconNamed requires a catalog and name"));
  }
  return find(rows, name, zxv_string("name"));
}

enum {
  ICON_VISIBLE,
  ICON_IMAGE,
  ICON_X,
  ICON_Y,
  ICON_WIDTH,
  ICON_HEIGHT,
  ICON_COLOR,
  ICON_LABEL
};

static zx_value icon_attribute(zx_value captures, zx_value arguments) {
  (void)arguments;
  zx_value context = u_at(captures, 0);
  int op = (int)zxv_as_number(u_at(captures, 1));
  zx_value props = u_get(context, "props");
  if (op == ICON_COLOR || op == ICON_LABEL) {
    zx_value reader = u_get(props, op == ICON_COLOR ? "color" : "label");
    if (zxv_truth(reader)) {
      return u_eval(reader);
    }
    if (op == ICON_COLOR) {
      return zxv_string("currentColor");
    }
  }
  zx_value id = u_read(props, "id");
  if (op == ICON_VISIBLE) {
    return zxv_boolean(!zxv_is_number(id) || zxv_as_number(id) != 0);
  }
  zx_value row = find(u_get(context, "catalog"), id, zxv_string("id"));
  switch (op) {
  case ICON_IMAGE:
    return u_get(row, "image");
  case ICON_X:
    return u_get(row, "x");
  case ICON_Y:
    return u_get(row, "y");
  case ICON_WIDTH:
    return u_get(row, "width");
  case ICON_HEIGHT:
    return u_get(row, "height");
  default:
    return u_get(row, "name");
  }
}

zx_value zx_icons_icon(zx_value props, zx_value catalog) {
  if (!u_is_object(props) || !zxv_is_array(catalog)) {
    zxv_throw(zxv_string("icons.Icon requires props and a catalog"));
  }
  zx_value model = zxv_object();
  u_set(model, "props", props);
  u_set(model, "catalog", catalog);
  zx_value node = u_node("img", "", zxv_undefined());
  u_attr(node, "when", u_bind(icon_attribute, model, ICON_VISIBLE, 0));
  u_attr(node, "src", u_bind(icon_attribute, model, ICON_IMAGE, 0));
  u_attr(node, "srcX", u_bind(icon_attribute, model, ICON_X, 0));
  u_attr(node, "srcY", u_bind(icon_attribute, model, ICON_Y, 0));
  u_attr(node, "srcWidth", u_bind(icon_attribute, model, ICON_WIDTH, 0));
  u_attr(node, "srcHeight", u_bind(icon_attribute, model, ICON_HEIGHT, 0));
  u_attr(node, "imageColor", u_bind(icon_attribute, model, ICON_COLOR, 0));
  u_attr(node, "alt", u_bind(icon_attribute, model, ICON_LABEL, 0));
  u_attr(node, "width", size(props));
  u_attr(node, "height", size(props));
  return node;
}
