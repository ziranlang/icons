import { zx_icons_catalog, zx_icons_by_id, zx_icons_by_name } from "./icons.c";
import type { Resource } from "ziran";
import ui from "./assets/ui.webp";

export interface IconDefinition {
  id: number;
  name: string;
  image: Resource;
  x: number;
  y: number;
  width: number;
  height: number;
}

const catalog = zx_icons_catalog as (image: Resource) => IconDefinition[];
const byId = zx_icons_by_id as (
  rows: IconDefinition[],
  id: number
) => IconDefinition | undefined;
const byName = zx_icons_by_name as (
  rows: IconDefinition[],
  name: string
) => IconDefinition | undefined;
export const icons: IconDefinition[] = catalog(ui);

export function icon(id: number): IconDefinition | undefined {
  return byId(icons, id);
}

export function iconNamed(name: string): IconDefinition | undefined {
  return byName(icons, name);
}
