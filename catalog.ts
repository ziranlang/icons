import { native } from "ziran";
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

const catalog = native("icons.catalog") as (image: Resource) => IconDefinition[];
const byId = native("icons.icon") as (
  rows: IconDefinition[],
  id: number
) => IconDefinition | undefined;
const byName = native("icons.iconNamed") as (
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
