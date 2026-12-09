const outline =
  "M12 2 A10 10 0 0 1 12 22 A10 10 0 0 1 12 2 " +
  "M12.707 8.46484 A1 1 0 0 0 11.293 8.46484 L8.46484 11.293 " +
  "A1 1 0 0 0 8.46484 12.707 L11.293 15.5352 " +
  "A1 1 0 0 0 12.707 15.5352 L15.5352 12.707 " +
  "A1 1 0 0 0 15.5352 11.293 L12.707 8.46484";

export function Coin(props: {
  size?: number;
  className?: string;
  label?: () => string;
}) {
  return (
    <svg
      width={props.size ?? 24}
      height={props.size ?? 24}
      viewBox="0 0 24 24"
      className={props.className}
      role={props.label ? "img" : undefined}
      aria-label={props.label ? props.label() : undefined}
      aria-hidden={props.label ? undefined : true}
    >
      <path d={outline} fill="currentColor" />
    </svg>
  );
}
