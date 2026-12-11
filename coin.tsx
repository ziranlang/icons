import { zx_icons_coin } from "./icons.c";
import type { Element } from "ziran";

interface CoinProps {
  size?: number;
  className?: string;
  label?: () => string;
}

const render = zx_icons_coin as (props: CoinProps) => Element;

export function Coin(props: CoinProps): Element {
  return render(props);
}
