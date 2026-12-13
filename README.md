# Icons

This is the generic UI icon module. It contains 62 interface symbols, their
stable IDs and crop metadata, one lossless WebP atlas, and a separate vector
coin. It has no dependency on the legacy Kryon runtime or build tools.
The catalog, lookup and reactive image attributes compile from `icons.c` into
portable ZX. The vector coin compiles separately from `coin.c` so a coin-only
import needs no catalog initialization. Both use the shared UI value helpers.

The artwork in the atlas is derived from MingCute, not newly authored Waozi
artwork. `assets/ui.json` records each source SVG path and pins upstream revision
`ca98bb55513a22ff0dab713aaf7870b512944653`. Four navigation symbols and the
expand symbol have generated source paths in that manifest. The original
catalog IDs remain stable so existing saved app data keeps the same meanings.

[`licenses/mingcute.txt`](licenses/mingcute.txt) contains the Apache 2.0 license
for that upstream artwork. It is attribution for the assets, not an extra icon
library or runtime dependency. The atlas and manifest are embedded resources;
no MingCute package is loaded by an application at runtime.

Import `Icon` from `icon.tsx` for UI or `icons`, `icon(id)`, `iconNamed(name)`
from `catalog.ts` for metadata. Lookups return `undefined` for unknown entries.
ID zero means no icon; all other IDs must exist. `Icon` accepts an `id` reader,
an optional pixel `size`, and an optional accessible `label` reader.
An optional `color` reader supplies an explicit hex tint. Otherwise, `Icon`
inherits the surrounding text color, including theme, hover, focus and disabled
colors. The atlas pixels and persisted icon IDs remain unchanged.

```tsx
import {Icon} from "../../modules/icons/icon";
<Icon id={() => 6} size={24} label={() => "Done"}/>
```

The compiler embeds imported PNG/WebP bytes in resources. Standalone compiled
modules retain resources when linked; native output embeds them too. No
JavaScript image files, external asset server or runtime source tree is needed.
Desktop, Android and browser hosts decode each sheet once and draw its crop.
The module does not depend on Habits.

Logos, programming languages, payments, platforms and tiles are excluded.
Profile pictures belong to the separate [Entity app](../../apps/waozi/entity/README.md). UI icon
IDs retain their original numbers; the removed categories leave intentional gaps.

Import `Coin` from `coin.tsx` for a copper coin with a rounded diamond opening.
It is derived from MingCute's filled `business/copper_coin` artwork under the
same Apache 2.0 license. The circle and rounded opening use SVG arcs;
no raster atlas entry or persisted numeric ID is added. The original source
package revision is `ecb030de834da7947f8f2b2746efb9ac6ba2f4d2`.

`Coin` accepts a pixel `size` (default 24), a CSS `className` and an optional
accessible `label` reader. It is decorative when no label is supplied. Its fill
uses `currentColor`, so the containing app controls its color through the same
system theme as text. Linux and Android use the shared SVG host; web uses SVG
DOM elements.

## Lucide SVG components

Map `lucide-react` to `ziran/icons/lucide-react` in the application's `[imports]`
table. The entry exports 43 named SVG components from Lucide 0.511.0, listed
in [the typed interface](lucide-react.ts). The [Lucide license](licenses/lucide.txt)
applies to the vector shapes. The components use the shared UI element format
and add no runtime dependency on React or an external asset server.

```tsx
import { Gauge } from "lucide-react";

<Gauge size={18} strokeWidth={1.5} aria-label="Load" />
```

The default size is 24, the stroke follows `currentColor` and unlabelled icons
are decorative. Use `absoluteStrokeWidth` to keep the stroke constant when the
size changes. Pass `className`, `role`, `aria-*` and SVG attributes as props.
