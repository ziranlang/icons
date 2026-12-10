import { native } from "ziran";
import type { Element } from "ziran";
import { icons } from "./catalog";
import type { IconDefinition } from "./catalog";

interface IconProps {
  id: () => number;
  size?: number;
  label?: () => string;
  color?: () => string;
}

const render = native("icons.Icon") as (
  props: IconProps,
  catalog: IconDefinition[]
) => Element;

/** ID zero is IconNone; unknown nonzero IDs fail resource validation. */
export function Icon(props: IconProps): Element {
  return render(props, icons);
}
