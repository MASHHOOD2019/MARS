# Asset Credits & Provenance

All image assets bundled in `Assets/` are **offline, procedurally synthesized astronomical surface maps and UI textures** generated specifically for **MARS — Planet Explorer** so that every planet has a unique, deterministic, offline-ready visual surface without relying on external URLs or placeholder reuse.

## Included Files

### `Assets/Planets/`
- `mercury.png` (1024x512) — Cratered silicate regolith & Caloris Basin map
- `venus.png` (1024x512) — Golden-cream sulfuric cloud bands
- `earth.png` (1024x512) — Equirectangular continents, bathymetry, deserts, mountains, polar ice
- `earth_clouds.png` (1024x512 RGBA) — Semi-transparent swirling cloud layer
- `mars.png` (1024x512) — Iron-oxide terrain, Valles Marineris, Olympus Mons, polar caps
- `jupiter.png` (1024x512) — Equatorial belts/zones & Great Red Spot
- `saturn.png` (1024x512) — Pale gold atmospheric bands & polar tint
- `saturn_ring.png` (512x64 RGBA) — Multi-band radial ring texture with Cassini Division
- `uranus.png` (1024x512) — Aquamarine methane atmosphere & polar hood
- `uranus_ring.png` (512x64 RGBA) — Subtle dark/icy radial ring texture
- `neptune.png` (1024x512) — Cobalt atmospheric bands, cirrus wisps & Great Dark Spot
- `sun.png` (1024x512) — Solar photosphere granulation texture

### `Assets/Backgrounds/`
- `space_backdrop.png` (1920x1080) — Deep space starfield & subtle nebula backdrop

### `Assets/Textures/`
- `glow_ring.png` (256x256 RGBA) — Soft radial atmospheric/solar glow sprite

### `Assets/Icons/`
- `app_icon.png` (256x256 RGBA) — Minimal white/terracotta orbital planet emblem

## Replacing With NASA / Public-Domain Imagery

To substitute any equirectangular planet map with verified NASA public-domain imagery (such as NASA Visible Earth Blue Marble or NASA JPL planetary maps), replace the corresponding `.png` file in `Assets/Planets/` while keeping the exact filename and equirectangular projection (latitude `+90` top to `-90` bottom, longitude `-180` left to `+180` right).
