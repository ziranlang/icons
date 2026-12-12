#ifndef ZIRAN_ICONS_SIZE_H
#define ZIRAN_ICONS_SIZE_H

#include "../ui/components.h"

static zx_value size(zx_value props) {
  zx_value value = u_get(props, "size");
  return u_is_undefined(value) || u_is_null(value) ? zxv_number(24) : value;
}

#endif
