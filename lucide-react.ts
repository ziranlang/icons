import type { Element } from "ziran";
import {
  lucide_Activity,
  lucide_ArrowDown,
  lucide_ArrowDownRight,
  lucide_ArrowLeftRight,
  lucide_ArrowRight,
  lucide_ArrowUp,
  lucide_ArrowUpRight,
  lucide_CalendarDays,
  lucide_CandlestickChart,
  lucide_ChartNoAxesCombined,
  lucide_Check,
  lucide_ChevronDown,
  lucide_ChevronRight,
  lucide_CircleDollarSign,
  lucide_CircleHelp,
  lucide_Clock3,
  lucide_Cpu,
  lucide_Database,
  lucide_Download,
  lucide_ExternalLink,
  lucide_Gauge,
  lucide_GripVertical,
  lucide_History,
  lucide_Landmark,
  lucide_Link2,
  lucide_LoaderCircle,
  lucide_Menu,
  lucide_Pause,
  lucide_Pickaxe,
  lucide_Play,
  lucide_Plus,
  lucide_Power,
  lucide_Radar,
  lucide_Radio,
  lucide_Rainbow,
  lucide_RefreshCw,
  lucide_RotateCcw,
  lucide_Search,
  lucide_Settings2,
  lucide_Sheet,
  lucide_ShieldAlert,
  lucide_ShieldCheck,
  lucide_Wallet,
  lucide_X
} from "./lucide.c";

export type LucideProps = {
  size?: number | string;
  color?: string;
  strokeWidth?: number | string;
  absoluteStrokeWidth?: boolean;
  className?: string;
  children?: unknown;
  [name: string]: unknown;
};
export type LucideIcon = (props: LucideProps) => Element;

export const Activity = lucide_Activity as LucideIcon;
export const ArrowDown = lucide_ArrowDown as LucideIcon;
export const ArrowDownRight = lucide_ArrowDownRight as LucideIcon;
export const ArrowLeftRight = lucide_ArrowLeftRight as LucideIcon;
export const ArrowRight = lucide_ArrowRight as LucideIcon;
export const ArrowUp = lucide_ArrowUp as LucideIcon;
export const ArrowUpRight = lucide_ArrowUpRight as LucideIcon;
export const CalendarDays = lucide_CalendarDays as LucideIcon;
export const CandlestickChart = lucide_CandlestickChart as LucideIcon;
export const ChartNoAxesCombined = lucide_ChartNoAxesCombined as LucideIcon;
export const Check = lucide_Check as LucideIcon;
export const ChevronDown = lucide_ChevronDown as LucideIcon;
export const ChevronRight = lucide_ChevronRight as LucideIcon;
export const CircleDollarSign = lucide_CircleDollarSign as LucideIcon;
export const CircleHelp = lucide_CircleHelp as LucideIcon;
export const Clock3 = lucide_Clock3 as LucideIcon;
export const Cpu = lucide_Cpu as LucideIcon;
export const Database = lucide_Database as LucideIcon;
export const Download = lucide_Download as LucideIcon;
export const ExternalLink = lucide_ExternalLink as LucideIcon;
export const Gauge = lucide_Gauge as LucideIcon;
export const GripVertical = lucide_GripVertical as LucideIcon;
export const History = lucide_History as LucideIcon;
export const Landmark = lucide_Landmark as LucideIcon;
export const Link2 = lucide_Link2 as LucideIcon;
export const LoaderCircle = lucide_LoaderCircle as LucideIcon;
export const Menu = lucide_Menu as LucideIcon;
export const Pause = lucide_Pause as LucideIcon;
export const Pickaxe = lucide_Pickaxe as LucideIcon;
export const Play = lucide_Play as LucideIcon;
export const Plus = lucide_Plus as LucideIcon;
export const Power = lucide_Power as LucideIcon;
export const Radar = lucide_Radar as LucideIcon;
export const Radio = lucide_Radio as LucideIcon;
export const Rainbow = lucide_Rainbow as LucideIcon;
export const RefreshCw = lucide_RefreshCw as LucideIcon;
export const RotateCcw = lucide_RotateCcw as LucideIcon;
export const Search = lucide_Search as LucideIcon;
export const Settings2 = lucide_Settings2 as LucideIcon;
export const Sheet = lucide_Sheet as LucideIcon;
export const ShieldAlert = lucide_ShieldAlert as LucideIcon;
export const ShieldCheck = lucide_ShieldCheck as LucideIcon;
export const Wallet = lucide_Wallet as LucideIcon;
export const X = lucide_X as LucideIcon;
