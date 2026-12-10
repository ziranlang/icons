#include "../ui/native.h"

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

static UI_NATIVE(catalog) {
  if (count != 1) {
    zx_error("icons.catalog requires an image resource");
  }
  UI_SCOPE;
  ZxValue rows = u_array(s);
  for (size_t i = 0; i < sizeof definitions / sizeof *definitions; i++) {
    ZxValue row = u_object(s);
    u_number(s, row, "id", definitions[i].id);
    u_set(s, row, "name", u_text(s, definitions[i].name));
    u_set(s, row, "image", args[0]);
    u_number(s, row, "x", definitions[i].x);
    u_number(s, row, "y", definitions[i].y);
    u_number(s, row, "width", definitions[i].width);
    u_number(s, row, "height", definitions[i].height);
    u_push(s, rows, row);
  }
  UI_RETURN(rows);
}

/* Search the exported guest array, preserving its identity and mutations. */
static ZxValue find(UiScope *s, ZxValue rows, ZxValue key, const char *field) {
  for (size_t i = 0; i < u_length(rows); i++) {
    ZxValue row = u_at(s, rows, i);
    if (zx_lua_raw_equal(u_get(s, row, field), key)) {
      return row;
    }
  }
  return zx_void();
}

static UI_NATIVE(by_id) {
  if (count != 2 || args[0].type != ZX_ARRAY) {
    zx_error("icons.icon requires a catalog and ID");
  }
  UI_SCOPE;
  UI_RETURN(find(s, args[0], args[1], "id"));
}

static UI_NATIVE(by_name) {
  if (count != 2 || args[0].type != ZX_ARRAY) {
    zx_error("icons.iconNamed requires a catalog and name");
  }
  UI_SCOPE;
  UI_RETURN(find(s, args[0], args[1], "name"));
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

static UI_NATIVE(icon_attribute) {
  UI_SCOPE;
  UI_CONTEXT;
  ZxValue props = u_get(s, context, "props");
  if (op == ICON_COLOR || op == ICON_LABEL) {
    ZxValue reader = u_get(s, props, op == ICON_COLOR ? "color" : "label");
    if (zx_truth(reader)) {
      UI_RETURN(u_eval(s, reader));
    }
    if (op == ICON_COLOR) {
      UI_RETURN(u_text(s, "currentColor"));
    }
  }
  ZxValue id = u_read(s, props, "id");
  if (op == ICON_VISIBLE) {
    UI_RETURN(zx_boolean(id.type != ZX_NUMBER || id.number != 0));
  }
  ZxValue row = find(s, u_get(s, context, "catalog"), id, "id");
  const char *fields[] = {"image", "x", "y", "width", "height"};
  UI_RETURN(u_get(s, row, op == ICON_LABEL ? "name" : fields[op - ICON_IMAGE]));
}

static ZxValue size(UiScope *s, ZxValue props) {
  ZxValue value = u_get(s, props, "size");
  return value.type == ZX_VOID || value.type == ZX_NULL ? zx_number(24) : value;
}

static UI_NATIVE(icon_component) {
  if (count != 2 || args[0].type != ZX_OBJECT || args[1].type != ZX_ARRAY) {
    zx_error("icons.Icon requires props and a catalog");
  }
  UI_SCOPE;
  ZxValue model = u_object(s), props = args[0];
  u_set(s, model, "props", props);
  u_set(s, model, "catalog", args[1]);
  ZxValue node = u_node(s, "img", "", zx_void());
  const char *attributes[] = {"when",     "src",       "srcX",       "srcY",
                              "srcWidth", "srcHeight", "imageColor", "alt"};
  for (int i = 0; i < 8; i++) {
    u_attr(s, node, attributes[i], u_bind(s, icon_attribute, model, i, 0));
  }
  u_attr(s, node, "width", size(s, props));
  u_attr(s, node, "height", size(s, props));
  UI_RETURN(node);
}

static const char outline[] =
    "M12 2 A10 10 0 0 1 12 22 A10 10 0 0 1 12 2 "
    "M12.707 8.46484 A1 1 0 0 0 11.293 8.46484 L8.46484 11.293 "
    "A1 1 0 0 0 8.46484 12.707 L11.293 15.5352 "
    "A1 1 0 0 0 12.707 15.5352 L15.5352 12.707 "
    "A1 1 0 0 0 15.5352 11.293 L12.707 8.46484";

static UI_NATIVE(coin_component) {
  if (count != 1 || args[0].type != ZX_OBJECT) {
    zx_error("icons.Coin requires props");
  }
  UI_SCOPE;
  ZxValue props = args[0], label = u_get(s, props, "label");
  ZxValue path = u_node(s, "path", "", zx_void());
  u_attr(s, path, "d", u_text(s, outline));
  u_attr(s, path, "fill", u_text(s, "currentColor"));
  ZxValue node = u_node(s, "svg", "", path);
  u_attr(s, node, "width", size(s, props));
  u_attr(s, node, "height", size(s, props));
  u_attr(s, node, "viewBox", u_text(s, "0 0 24 24"));
  u_attr(s, node, "className", u_get(s, props, "className"));
  u_attr(s, node, "role", zx_truth(label) ? u_text(s, "img") : zx_void());
  u_attr(s, node, "aria-label", zx_truth(label) ? label : zx_void());
  u_attr(s, node, "aria-hidden", zx_truth(label) ? zx_void() : zx_boolean(1));
  UI_RETURN(node);
}

void zx_icons_register(ZxRuntime *r, void *host) {
  (void)host;
  zx_register_native(r, "icons.catalog", catalog);
  zx_register_native(r, "icons.icon", by_id);
  zx_register_native(r, "icons.iconNamed", by_name);
  zx_register_native(r, "icons.Icon", icon_component);
  zx_register_native(r, "icons.Coin", coin_component);
}
