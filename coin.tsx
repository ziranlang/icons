import { native } from "ziran";
import type { Element } from "ziran";

interface CoinProps {
  size?: number;
  className?: string;
  label?: () => string;
}

const render = native("icons.Coin") as (props: CoinProps) => Element;

export function Coin(props: CoinProps): Element {
  return render(props);
}
