#include "../ui/components.h"

/* Released catalog IDs and atlas crops stay stable across frontends. */
static const struct {
  int id;
  const char *name;
  int x, y, width, height;
} definitions[] = {
    {1, "activity", 0, 0, 64, 64},
    {2, "amen", 64, 0, 64, 64},
    {3, "backward", 128, 0, 64, 64},
    {4, "c", 192, 0, 64, 64},
    {5, "calendar", 256, 0, 64, 64},
    {6, "check", 320, 0, 64, 64},
    {7, "edit", 384, 0, 64, 64},
    {8, "eye", 448, 0, 64, 64},
    {9, "eye_off", 0, 64, 64, 64},
    {10, "fingerprint", 64, 64, 64, 64},
    {11, "forward", 128, 64, 64, 64},
    {12, "gear", 192, 64, 64, 64},
    {13, "globe", 256, 64, 64, 64},
    {14, "home", 320, 64, 64, 64},
    {15, "jupiter", 384, 64, 64, 64},
    {21, "left", 448, 64, 64, 64},
    {22, "lightoff", 0, 128, 64, 64},
    {23, "lighton", 64, 128, 64, 64},
    {24, "link", 128, 128, 64, 64},
    {25, "manual", 192, 128, 64, 64},
    {26, "mars", 256, 128, 64, 64},
    {27, "mercury", 320, 128, 64, 64},
    {28, "moon", 384, 128, 64, 64},
    {29, "music", 448, 128, 64, 64},
    {30, "mute", 0, 192, 64, 64},
    {31, "nav_habits", 128, 448, 64, 64},
    {32, "nav_list", 64, 448, 64, 64},
    {33, "nav_practice", 192, 448, 64, 64},
    {34, "nav_settings", 256, 448, 64, 64},
    {35, "pause", 64, 192, 64, 64},
    {39, "pencil", 128, 192, 64, 64},
    {40, "pet", 192, 192, 64, 64},
    {89, "play", 256, 192, 64, 64},
    {90, "plus", 320, 192, 64, 64},
    {91, "profile", 384, 192, 64, 64},
    {94, "return", 448, 192, 64, 64},
    {95, "right", 0, 256, 64, 64},
    {96, "rocket", 64, 256, 64, 64},
    {97, "routine", 128, 256, 64, 64},
    {98, "saturn", 192, 256, 64, 64},
    {99, "save", 256, 256, 64, 64},
    {100, "sound", 320, 256, 64, 64},
    {101, "sound0", 384, 256, 64, 64},
    {102, "sound1", 448, 256, 64, 64},
    {103, "sound2", 0, 320, 64, 64},
    {104, "sound3", 64, 320, 64, 64},
    {105, "stack", 128, 320, 64, 64},
    {106, "stat", 192, 320, 64, 64},
    {107, "sun", 256, 320, 64, 64},
    {108, "text", 320, 320, 64, 64},
    {113, "timeline", 384, 320, 64, 64},
    {114, "todos", 448, 320, 64, 64},
    {115, "trash", 0, 384, 64, 64},
    {116, "venus", 64, 384, 64, 64},
    {117, "warning", 0, 448, 64, 64},
    {118, "weekly", 128, 384, 64, 64},
    {119, "workbook/clear_formatting", 192, 384, 64, 64},
    {120, "workbook/fill_color", 256, 384, 64, 64},
    {121, "workbook/text_color", 320, 384, 64, 64},
    {122, "wrench", 384, 384, 64, 64},
    {123, "x", 448, 384, 64, 64},
    {127, "expand", 320, 448, 64, 64},
};

zx_value zx_icons_catalog(zx_value image) {
  zx_value rows = zxv_array();
  for (size_t i = 0; i < sizeof definitions / sizeof *definitions; i++) {
    zx_value row = zxv_object();
    u_number(row, "id", definitions[i].id);
    u_set(row, "name", zxv_string(definitions[i].name));
    u_set(row, "image", image);
    u_number(row, "x", definitions[i].x);
    u_number(row, "y", definitions[i].y);
    u_number(row, "width", definitions[i].width);
    u_number(row, "height", definitions[i].height);
    u_push(rows, row);
  }
  return rows;
}

/* Search the exported guest array, preserving its identity and mutations. */
static zx_value find(zx_value rows, zx_value key, const char *field) {
  for (size_t i = 0; i < u_length(rows); i++) {
    zx_value row = u_at(rows, i);
    if (zxv_equal(u_get(row, field), key)) {
      return row;
    }
  }
  return zxv_undefined();
}

zx_value zx_icons_by_id(zx_value rows, zx_value id) {
  if (!zxv_is_array(rows)) {
    zxv_throw(zxv_string("icons.icon requires a catalog and ID"));
  }
  return find(rows, id, "id");
}

zx_value zx_icons_by_name(zx_value rows, zx_value name) {
  if (!zxv_is_array(rows)) {
    zxv_throw(zxv_string("icons.iconNamed requires a catalog and name"));
  }
  return find(rows, name, "name");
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
  zx_value row = find(u_get(context, "catalog"), id, "id");
  const char *fields[] = {"image", "x", "y", "width", "height"};
  return u_get(row, op == ICON_LABEL ? "name" : fields[op - ICON_IMAGE]);
}

static zx_value size(zx_value props) {
  zx_value value = u_get(props, "size");
  return u_is_undefined(value) || u_is_null(value) ? zxv_number(24) : value;
}

zx_value zx_icons_icon(zx_value props, zx_value catalog) {
  if (!u_is_object(props) || !zxv_is_array(catalog)) {
    zxv_throw(zxv_string("icons.Icon requires props and a catalog"));
  }
  zx_value model = zxv_object();
  u_set(model, "props", props);
  u_set(model, "catalog", catalog);
  zx_value node = u_node("img", "", zxv_undefined());
  const char *attributes[] = {"when",     "src",       "srcX",       "srcY",
                              "srcWidth", "srcHeight", "imageColor", "alt"};
  for (int i = 0; i < 8; i++) {
    u_attr(node, attributes[i], u_bind(icon_attribute, model, i, 0));
  }
  u_attr(node, "width", size(props));
  u_attr(node, "height", size(props));
  return node;
}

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
