/* SVG geometry from lucide-react 0.511.0. See licenses/lucide.txt. */
#include "../ui/components.h"

static zx_value svg_node(zx_value tag, zx_value props, zx_value children,
                         zx_value key) {
  zx_value node = u_element(tag, props, children);
  u_set(node, "type", tag);
  u_set(node, "key", key);
  return node;
}

static void shape(zx_value list, zx_value tag, zx_value attributes, zx_value key) {
  u_push(list, svg_node(tag, attributes, zxv_array(), key));
}

static zx_value icon(zx_value input, zx_value classes, zx_value shapes) {
  zx_value props = u_is_object(input) ? input : zxv_object();
  zx_value size = u_get(props, "size"), width = u_get(props, "strokeWidth");
  zx_value color = u_get(props, "color"), extra = u_get(props, "className");
  zx_value children = u_get(props, "children");
  if (u_is_undefined(size)) {
    size = zxv_number(24);
  }
  if (u_is_undefined(width)) {
    width = zxv_number(2);
  }
  if (zxv_truth(u_get(props, "absoluteStrokeWidth"))) {
    width = zxv_number(zxv_as_number(width) * 24 / zxv_as_number(size));
  }
  if (zxv_is_string(extra) && zxv_length(zxv_method0(extra, "trim")) &&
      !zxv_equal(extra, classes)) {
    classes = zxv_method0(zxv_concat(u_suffix(classes, " "), extra), "trim");
  }
  zx_value attrs = zxv_object();
  u_set(attrs, "xmlns", zxv_string("http://www.w3.org/2000/svg"));
  u_set(attrs, "width", size);
  u_set(attrs, "height", size);
  u_set(attrs, "viewBox", zxv_string("0 0 24 24"));
  u_set(attrs, "fill", zxv_string("none"));
  u_set(attrs, "stroke", u_is_undefined(color) ? zxv_string("currentColor") : color);
  u_set(attrs, "stroke-width", width);
  u_set(attrs, "stroke-linecap", zxv_string("round"));
  u_set(attrs, "stroke-linejoin", zxv_string("round"));
  u_set(attrs, "className", zxv_concat(zxv_string("lucide "), classes));
  int labelled = zxv_truth(children);
  zx_value keys = zxv_keys(props);
  for (size_t i = 0; i < u_length(keys); i++) {
    zx_value key = u_at(keys, i);
    if (u_is(key, "size") || u_is(key, "color") || u_is(key, "strokeWidth") ||
        u_is(key, "absoluteStrokeWidth") || u_is(key, "className") ||
        u_is(key, "children") || u_is(key, "key")) {
      continue;
    }
    if (u_is(key, "title") || u_is(key, "role") ||
        zxv_truth(zxv_method1(key, "startsWith", zxv_string("aria-")))) {
      labelled = 1;
    }
    zxv_set(attrs, key, zxv_get(props, key));
  }
  if (!labelled) {
    u_set(attrs, "aria-hidden", zxv_string("true"));
  }
  if (zxv_is_array(children)) {
    for (size_t i = 0; i < u_length(children); i++) {
      u_push(shapes, u_at(children, i));
    }
  } else if (!u_is_undefined(children)) {
    u_push(shapes, children);
  }
  return svg_node(zxv_string("svg"), attrs, shapes, zxv_null());
}

// Icon paths and stable child keys follow the upstream component names.

zx_value lucide_Activity(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"),
        zxv_record(
            "d", zxv_string(
                     "M22 12h-2.48a2 2 0 0 0-1.93 1.46l-2.35 8.36a.25.25 0 0 1-.48 "
                     "0L9.24 2.18a.25.25 0 0 0-.48 0l-2.35 8.36A2 2 0 0 1 4.49 12H2")),
        zxv_string("169zse"));
  return icon(props, zxv_string("lucide-activity"), shapes);
}

zx_value lucide_ArrowDown(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 5v14")),
        zxv_string("s699le"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("m19 12-7 7-7-7")),
        zxv_string("1idqje"));
  return icon(props, zxv_string("lucide-arrow-down"), shapes);
}

zx_value lucide_ArrowDownRight(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("m7 7 10 10")),
        zxv_string("1fmybs"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M17 7v10H7")),
        zxv_string("6fjiku"));
  return icon(props, zxv_string("lucide-arrow-down-right"), shapes);
}

zx_value lucide_ArrowLeftRight(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M8 3 4 7l4 4")),
        zxv_string("9rb6wj"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M4 7h16")),
        zxv_string("6tx8e3"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("m16 21 4-4-4-4")),
        zxv_string("siv7j2"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M20 17H4")),
        zxv_string("h6l3hr"));
  return icon(props, zxv_string("lucide-arrow-left-right"), shapes);
}

zx_value lucide_ArrowRight(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M5 12h14")),
        zxv_string("1ays0h"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("m12 5 7 7-7 7")),
        zxv_string("xquz4c"));
  return icon(props, zxv_string("lucide-arrow-right"), shapes);
}

zx_value lucide_ArrowUp(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("m5 12 7-7 7 7")),
        zxv_string("hav0vg"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 19V5")),
        zxv_string("x0mq9r"));
  return icon(props, zxv_string("lucide-arrow-up"), shapes);
}

zx_value lucide_ArrowUpRight(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M7 7h10v10")),
        zxv_string("1tivn9"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M7 17 17 7")),
        zxv_string("1vkiza"));
  return icon(props, zxv_string("lucide-arrow-up-right"), shapes);
}

zx_value lucide_CalendarDays(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M8 2v4")),
        zxv_string("1cmpym"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M16 2v4")),
        zxv_string("4m81vk"));
  shape(shapes, zxv_string("rect"),
        zxv_record("width", zxv_string("18"), "height", zxv_string("18"), "x",
                   zxv_string("3"), "y", zxv_string("4"), "rx", zxv_string("2")),
        zxv_string("1hopcy"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M3 10h18")),
        zxv_string("8toen8"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M8 14h.01")),
        zxv_string("6423bh"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 14h.01")),
        zxv_string("1etili"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M16 14h.01")),
        zxv_string("1gbofw"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M8 18h.01")),
        zxv_string("lrp35t"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 18h.01")),
        zxv_string("mhygvu"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M16 18h.01")),
        zxv_string("kzsmim"));
  return icon(props, zxv_string("lucide-calendar-days"), shapes);
}

zx_value lucide_CandlestickChart(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M9 5v4")),
        zxv_string("14uxtq"));
  shape(shapes, zxv_string("rect"),
        zxv_record("width", zxv_string("4"), "height", zxv_string("6"), "x",
                   zxv_string("7"), "y", zxv_string("9"), "rx", zxv_string("1")),
        zxv_string("f4fvz0"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M9 15v2")),
        zxv_string("r5rk32"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M17 3v2")),
        zxv_string("1l2re6"));
  shape(shapes, zxv_string("rect"),
        zxv_record("width", zxv_string("4"), "height", zxv_string("8"), "x",
                   zxv_string("15"), "y", zxv_string("5"), "rx", zxv_string("1")),
        zxv_string("z38je5"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M17 13v3")),
        zxv_string("5l0wba"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M3 3v16a2 2 0 0 0 2 2h16")), zxv_string("c24i48"));
  return icon(props, zxv_string("lucide-chart-candlestick"), shapes);
}

zx_value lucide_ChartNoAxesCombined(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 16v5")),
        zxv_string("zza2cw"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M16 14v7")),
        zxv_string("1g90b9"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M20 10v11")),
        zxv_string("1iqoj0"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("m22 3-8.646 8.646a.5.5 0 0 1-.708 0L9.354 "
                                   "8.354a.5.5 0 0 0-.707 0L2 15")),
        zxv_string("1fw8x9"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M4 18v3")),
        zxv_string("1yp0dc"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M8 14v7")),
        zxv_string("n3cwzv"));
  return icon(props, zxv_string("lucide-chart-no-axes-combined"), shapes);
}

zx_value lucide_Check(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M20 6 9 17l-5-5")),
        zxv_string("1gmf2c"));
  return icon(props, zxv_string("lucide-check"), shapes);
}

zx_value lucide_ChevronDown(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("m6 9 6 6 6-6")),
        zxv_string("qrunsl"));
  return icon(props, zxv_string("lucide-chevron-down"), shapes);
}

zx_value lucide_ChevronRight(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("m9 18 6-6-6-6")),
        zxv_string("mthhwq"));
  return icon(props, zxv_string("lucide-chevron-right"), shapes);
}

zx_value lucide_CircleDollarSign(zx_value props) {
  zx_value shapes = zxv_array();
  shape(
      shapes, zxv_string("circle"),
      zxv_record("cx", zxv_string("12"), "cy", zxv_string("12"), "r", zxv_string("10")),
      zxv_string("1mglay"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M16 8h-6a2 2 0 1 0 0 4h4a2 2 0 1 1 0 4H8")),
        zxv_string("1h4pet"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 18V6")),
        zxv_string("zqpxq5"));
  return icon(props, zxv_string("lucide-circle-dollar-sign"), shapes);
}

zx_value lucide_CircleHelp(zx_value props) {
  zx_value shapes = zxv_array();
  shape(
      shapes, zxv_string("circle"),
      zxv_record("cx", zxv_string("12"), "cy", zxv_string("12"), "r", zxv_string("10")),
      zxv_string("1mglay"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M9.09 9a3 3 0 0 1 5.83 1c0 2-3 3-3 3")),
        zxv_string("1u773s"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 17h.01")),
        zxv_string("p32p05"));
  return icon(props, zxv_string("lucide-circle-help"), shapes);
}

zx_value lucide_Clock3(zx_value props) {
  zx_value shapes = zxv_array();
  shape(
      shapes, zxv_string("circle"),
      zxv_record("cx", zxv_string("12"), "cy", zxv_string("12"), "r", zxv_string("10")),
      zxv_string("1mglay"));
  shape(shapes, zxv_string("polyline"),
        zxv_record("points", zxv_string("12 6 12 12 16.5 12")), zxv_string("1aq6pp"));
  return icon(props, zxv_string("lucide-clock3 lucide-clock-3"), shapes);
}

zx_value lucide_Cpu(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 20v2")),
        zxv_string("1lh1kg"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 2v2")),
        zxv_string("tus03m"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M17 20v2")),
        zxv_string("1rnc9c"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M17 2v2")),
        zxv_string("11trls"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M2 12h2")),
        zxv_string("1t8f8n"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M2 17h2")),
        zxv_string("7oei6x"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M2 7h2")),
        zxv_string("asdhe0"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M20 12h2")),
        zxv_string("1q8mjw"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M20 17h2")),
        zxv_string("1fpfkl"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M20 7h2")),
        zxv_string("1o8tra"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M7 20v2")),
        zxv_string("4gnj0m"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M7 2v2")),
        zxv_string("1i4yhu"));
  shape(shapes, zxv_string("rect"),
        zxv_record("x", zxv_string("4"), "y", zxv_string("4"), "width",
                   zxv_string("16"), "height", zxv_string("16"), "rx", zxv_string("2")),
        zxv_string("1vbyd7"));
  shape(shapes, zxv_string("rect"),
        zxv_record("x", zxv_string("8"), "y", zxv_string("8"), "width", zxv_string("8"),
                   "height", zxv_string("8"), "rx", zxv_string("1")),
        zxv_string("z9xiuo"));
  return icon(props, zxv_string("lucide-cpu"), shapes);
}

zx_value lucide_Database(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("ellipse"),
        zxv_record("cx", zxv_string("12"), "cy", zxv_string("5"), "rx", zxv_string("9"),
                   "ry", zxv_string("3")),
        zxv_string("msslwz"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M3 5V19A9 3 0 0 0 21 19V5")), zxv_string("1wlel7"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M3 12A9 3 0 0 0 21 12")), zxv_string("mv7ke4"));
  return icon(props, zxv_string("lucide-database"), shapes);
}

zx_value lucide_Download(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 15V3")),
        zxv_string("m9g1x1"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M21 15v4a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2v-4")),
        zxv_string("ih7n3h"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("m7 10 5 5 5-5")),
        zxv_string("brsn70"));
  return icon(props, zxv_string("lucide-download"), shapes);
}

zx_value lucide_ExternalLink(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M15 3h6v6")),
        zxv_string("1q9fwt"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M10 14 21 3")),
        zxv_string("gplh6r"));
  shape(
      shapes, zxv_string("path"),
      zxv_record(
          "d", zxv_string("M18 13v6a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2V8a2 2 0 0 1 2-2h6")),
      zxv_string("a6xqqp"));
  return icon(props, zxv_string("lucide-external-link"), shapes);
}

zx_value lucide_Gauge(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("m12 14 4-4")),
        zxv_string("9kzdfg"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M3.34 19a10 10 0 1 1 17.32 0")),
        zxv_string("19p75a"));
  return icon(props, zxv_string("lucide-gauge"), shapes);
}

zx_value lucide_GripVertical(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("circle"),
        zxv_record("cx", zxv_string("9"), "cy", zxv_string("12"), "r", zxv_string("1")),
        zxv_string("1vctgf"));
  shape(shapes, zxv_string("circle"),
        zxv_record("cx", zxv_string("9"), "cy", zxv_string("5"), "r", zxv_string("1")),
        zxv_string("hp0tcf"));
  shape(shapes, zxv_string("circle"),
        zxv_record("cx", zxv_string("9"), "cy", zxv_string("19"), "r", zxv_string("1")),
        zxv_string("fkjjf6"));
  shape(
      shapes, zxv_string("circle"),
      zxv_record("cx", zxv_string("15"), "cy", zxv_string("12"), "r", zxv_string("1")),
      zxv_string("1tmaij"));
  shape(shapes, zxv_string("circle"),
        zxv_record("cx", zxv_string("15"), "cy", zxv_string("5"), "r", zxv_string("1")),
        zxv_string("19l28e"));
  shape(
      shapes, zxv_string("circle"),
      zxv_record("cx", zxv_string("15"), "cy", zxv_string("19"), "r", zxv_string("1")),
      zxv_string("f4zoj3"));
  return icon(props, zxv_string("lucide-grip-vertical"), shapes);
}

zx_value lucide_History(zx_value props) {
  zx_value shapes = zxv_array();
  shape(
      shapes, zxv_string("path"),
      zxv_record("d", zxv_string("M3 12a9 9 0 1 0 9-9 9.75 9.75 0 0 0-6.74 2.74L3 8")),
      zxv_string("1357e3"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M3 3v5h5")),
        zxv_string("1xhq8a"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 7v5l4 2")),
        zxv_string("1fdv2h"));
  return icon(props, zxv_string("lucide-history"), shapes);
}

zx_value lucide_Landmark(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M10 18v-7")),
        zxv_string("wt116b"));
  shape(shapes, zxv_string("path"),
        zxv_record(
            "d", zxv_string(
                     "M11.12 2.198a2 2 0 0 1 1.76.006l7.866 "
                     "3.847c.476.233.31.949-.22.949H3.474c-.53 0-.695-.716-.22-.949z")),
        zxv_string("1m329m"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M14 18v-7")),
        zxv_string("vav6t3"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M18 18v-7")),
        zxv_string("aexdmj"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M3 22h18")),
        zxv_string("8prr45"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M6 18v-7")),
        zxv_string("1ivflk"));
  return icon(props, zxv_string("lucide-landmark"), shapes);
}

zx_value lucide_Link2(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M9 17H7A5 5 0 0 1 7 7h2")), zxv_string("8i5ue5"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M15 7h2a5 5 0 1 1 0 10h-2")), zxv_string("1b9ql8"));
  shape(shapes, zxv_string("line"),
        zxv_record("x1", zxv_string("8"), "x2", zxv_string("16"), "y1",
                   zxv_string("12"), "y2", zxv_string("12")),
        zxv_string("1jonct"));
  return icon(props, zxv_string("lucide-link2 lucide-link-2"), shapes);
}

zx_value lucide_LoaderCircle(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M21 12a9 9 0 1 1-6.219-8.56")),
        zxv_string("13zald"));
  return icon(props, zxv_string("lucide-loader-circle"), shapes);
}

zx_value lucide_Menu(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M4 12h16")),
        zxv_string("1lakjw"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M4 18h16")),
        zxv_string("19g7jn"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M4 6h16")),
        zxv_string("1o0s65"));
  return icon(props, zxv_string("lucide-menu"), shapes);
}

zx_value lucide_Pause(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("rect"),
        zxv_record("x", zxv_string("14"), "y", zxv_string("4"), "width",
                   zxv_string("4"), "height", zxv_string("16"), "rx", zxv_string("1")),
        zxv_string("zuxfzm"));
  shape(shapes, zxv_string("rect"),
        zxv_record("x", zxv_string("6"), "y", zxv_string("4"), "width", zxv_string("4"),
                   "height", zxv_string("16"), "rx", zxv_string("1")),
        zxv_string("1okwgv"));
  return icon(props, zxv_string("lucide-pause"), shapes);
}

zx_value lucide_Pickaxe(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"),
        zxv_record("d",
                   zxv_string("M14.531 12.469 6.619 20.38a1 1 0 1 1-3-3l7.912-7.912")),
        zxv_string("we99rg"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M15.686 4.314A12.5 12.5 0 0 0 5.461 2.958 1 1 0 0 "
                                   "0 5.58 4.71a22 22 0 0 1 6.318 3.393")),
        zxv_string("1w6hck"));
  shape(shapes, zxv_string("path"),
        zxv_record("d",
                   zxv_string("M17.7 3.7a1 1 0 0 0-1.4 0l-4.6 4.6a1 1 0 0 0 0 1.4l2.6 "
                              "2.6a1 1 0 0 0 1.4 0l4.6-4.6a1 1 0 0 0 0-1.4z")),
        zxv_string("15hgfx"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M19.686 8.314a12.501 12.501 0 0 1 1.356 10.225 1 1 "
                                   "0 0 1-1.751-.119 22 22 0 0 0-3.393-6.319")),
        zxv_string("452b4h"));
  return icon(props, zxv_string("lucide-pickaxe"), shapes);
}

zx_value lucide_Play(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("polygon"),
        zxv_record("points", zxv_string("6 3 20 12 6 21 6 3")), zxv_string("1oa8hb"));
  return icon(props, zxv_string("lucide-play"), shapes);
}

zx_value lucide_Plus(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M5 12h14")),
        zxv_string("1ays0h"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 5v14")),
        zxv_string("s699le"));
  return icon(props, zxv_string("lucide-plus"), shapes);
}

zx_value lucide_Power(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 2v10")),
        zxv_string("mnfbl"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M18.4 6.6a9 9 0 1 1-12.77.04")),
        zxv_string("obofu9"));
  return icon(props, zxv_string("lucide-power"), shapes);
}

zx_value lucide_Radar(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M19.07 4.93A10 10 0 0 0 6.99 3.34")),
        zxv_string("z3du51"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M4 6h.01")),
        zxv_string("oypzma"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M2.29 9.62A10 10 0 1 0 21.31 8.35")),
        zxv_string("qzzz0"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M16.24 7.76A6 6 0 1 0 8.23 16.67")),
        zxv_string("1yjesh"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 18h.01")),
        zxv_string("mhygvu"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M17.99 11.66A6 6 0 0 1 15.77 16.67")),
        zxv_string("1u2y91"));
  shape(
      shapes, zxv_string("circle"),
      zxv_record("cx", zxv_string("12"), "cy", zxv_string("12"), "r", zxv_string("2")),
      zxv_string("1c9p78"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("m13.41 10.59 5.66-5.66")), zxv_string("mhq4k0"));
  return icon(props, zxv_string("lucide-radar"), shapes);
}

zx_value lucide_Radio(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M4.9 19.1C1 15.2 1 8.8 4.9 4.9")),
        zxv_string("1vaf9d"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M7.8 16.2c-2.3-2.3-2.3-6.1 0-8.5")),
        zxv_string("u1ii0m"));
  shape(
      shapes, zxv_string("circle"),
      zxv_record("cx", zxv_string("12"), "cy", zxv_string("12"), "r", zxv_string("2")),
      zxv_string("1c9p78"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M16.2 7.8c2.3 2.3 2.3 6.1 0 8.5")),
        zxv_string("1j5fej"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M19.1 4.9C23 8.8 23 15.1 19.1 19")),
        zxv_string("10b0cb"));
  return icon(props, zxv_string("lucide-radio"), shapes);
}

zx_value lucide_Rainbow(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M22 17a10 10 0 0 0-20 0")), zxv_string("ozegv"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M6 17a6 6 0 0 1 12 0")),
        zxv_string("5giftw"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M10 17a2 2 0 0 1 4 0")),
        zxv_string("gnsikk"));
  return icon(props, zxv_string("lucide-rainbow"), shapes);
}

zx_value lucide_RefreshCw(zx_value props) {
  zx_value shapes = zxv_array();
  shape(
      shapes, zxv_string("path"),
      zxv_record("d", zxv_string("M3 12a9 9 0 0 1 9-9 9.75 9.75 0 0 1 6.74 2.74L21 8")),
      zxv_string("v9h5vc"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M21 3v5h-5")),
        zxv_string("1q7to0"));
  shape(shapes, zxv_string("path"),
        zxv_record("d",
                   zxv_string("M21 12a9 9 0 0 1-9 9 9.75 9.75 0 0 1-6.74-2.74L3 16")),
        zxv_string("3uifl3"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M8 16H3v5")),
        zxv_string("1cv678"));
  return icon(props, zxv_string("lucide-refresh-cw"), shapes);
}

zx_value lucide_RotateCcw(zx_value props) {
  zx_value shapes = zxv_array();
  shape(
      shapes, zxv_string("path"),
      zxv_record("d", zxv_string("M3 12a9 9 0 1 0 9-9 9.75 9.75 0 0 0-6.74 2.74L3 8")),
      zxv_string("1357e3"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M3 3v5h5")),
        zxv_string("1xhq8a"));
  return icon(props, zxv_string("lucide-rotate-ccw"), shapes);
}

zx_value lucide_Search(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("m21 21-4.34-4.34")),
        zxv_string("14j7rj"));
  shape(
      shapes, zxv_string("circle"),
      zxv_record("cx", zxv_string("11"), "cy", zxv_string("11"), "r", zxv_string("8")),
      zxv_string("4ej97u"));
  return icon(props, zxv_string("lucide-search"), shapes);
}

zx_value lucide_Settings2(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M20 7h-9")),
        zxv_string("3s1dr2"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M14 17H5")),
        zxv_string("gfn3mx"));
  shape(
      shapes, zxv_string("circle"),
      zxv_record("cx", zxv_string("17"), "cy", zxv_string("17"), "r", zxv_string("3")),
      zxv_string("18b49y"));
  shape(shapes, zxv_string("circle"),
        zxv_record("cx", zxv_string("7"), "cy", zxv_string("7"), "r", zxv_string("3")),
        zxv_string("dfmy0x"));
  return icon(props, zxv_string("lucide-settings2 lucide-settings-2"), shapes);
}

zx_value lucide_Sheet(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("rect"),
        zxv_record("width", zxv_string("18"), "height", zxv_string("18"), "x",
                   zxv_string("3"), "y", zxv_string("3"), "rx", zxv_string("2"), "ry",
                   zxv_string("2")),
        zxv_string("1m3agn"));
  shape(shapes, zxv_string("line"),
        zxv_record("x1", zxv_string("3"), "x2", zxv_string("21"), "y1", zxv_string("9"),
                   "y2", zxv_string("9")),
        zxv_string("1vqk6q"));
  shape(shapes, zxv_string("line"),
        zxv_record("x1", zxv_string("3"), "x2", zxv_string("21"), "y1",
                   zxv_string("15"), "y2", zxv_string("15")),
        zxv_string("o2sbyz"));
  shape(shapes, zxv_string("line"),
        zxv_record("x1", zxv_string("9"), "x2", zxv_string("9"), "y1", zxv_string("9"),
                   "y2", zxv_string("21")),
        zxv_string("1ib60c"));
  shape(shapes, zxv_string("line"),
        zxv_record("x1", zxv_string("15"), "x2", zxv_string("15"), "y1",
                   zxv_string("9"), "y2", zxv_string("21")),
        zxv_string("1n26ft"));
  return icon(props, zxv_string("lucide-sheet"), shapes);
}

zx_value lucide_ShieldAlert(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"),
        zxv_record("d",
                   zxv_string("M20 13c0 5-3.5 7.5-7.66 8.95a1 1 0 0 1-.67-.01C7.5 20.5 "
                              "4 18 4 13V6a1 1 0 0 1 1-1c2 0 4.5-1.2 6.24-2.72a1.17 "
                              "1.17 0 0 1 1.52 0C14.51 3.81 17 5 19 5a1 1 0 0 1 1 1z")),
        zxv_string("oel41y"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 8v4")),
        zxv_string("1got3b"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M12 16h.01")),
        zxv_string("1drbdi"));
  return icon(props, zxv_string("lucide-shield-alert"), shapes);
}

zx_value lucide_ShieldCheck(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"),
        zxv_record("d",
                   zxv_string("M20 13c0 5-3.5 7.5-7.66 8.95a1 1 0 0 1-.67-.01C7.5 20.5 "
                              "4 18 4 13V6a1 1 0 0 1 1-1c2 0 4.5-1.2 6.24-2.72a1.17 "
                              "1.17 0 0 1 1.52 0C14.51 3.81 17 5 19 5a1 1 0 0 1 1 1z")),
        zxv_string("oel41y"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("m9 12 2 2 4-4")),
        zxv_string("dzmm74"));
  return icon(props, zxv_string("lucide-shield-check"), shapes);
}

zx_value lucide_Wallet(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"),
        zxv_record("d",
                   zxv_string("M19 7V4a1 1 0 0 0-1-1H5a2 2 0 0 0 0 4h15a1 1 0 0 1 1 "
                              "1v4h-3a2 2 0 0 0 0 4h3a1 1 0 0 0 1-1v-2a1 1 0 0 0-1-1")),
        zxv_string("18etb6"));
  shape(shapes, zxv_string("path"),
        zxv_record("d", zxv_string("M3 5v14a2 2 0 0 0 2 2h15a1 1 0 0 0 1-1v-4")),
        zxv_string("xoc0q4"));
  return icon(props, zxv_string("lucide-wallet"), shapes);
}

zx_value lucide_X(zx_value props) {
  zx_value shapes = zxv_array();
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("M18 6 6 18")),
        zxv_string("1bl5f8"));
  shape(shapes, zxv_string("path"), zxv_record("d", zxv_string("m6 6 12 12")),
        zxv_string("d8bk6v"));
  return icon(props, zxv_string("lucide-x"), shapes);
}
