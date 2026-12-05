# Asset Credits & Provenance

The planet maps, Earth cloud layer, ring textures, backdrop, and glow in `Assets/` are the existing **offline, procedurally synthesized artwork** supplied with this project. They are not NASA photographs or verified scientific basemaps. They are local illustrative assets and require no runtime network access.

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

## Landing-page reference

The original UI reference image in `../public/assets/aistudio/Mars_b82fd755.jpg` is used only to guide the landing-page layout. Its creator/license metadata was not present in this repository; it is not copied into the executable assets or presented as planet artwork.

## Replacing With NASA / Public-Domain Imagery

To substitute any equirectangular planet map with verified NASA public-domain imagery (such as NASA Visible Earth Blue Marble or NASA JPL planetary maps), replace the corresponding `.png` file in `Assets/Planets/` while keeping the exact filename and equirectangular projection (latitude `+90` top to `-90` bottom, longitude `-180` left to `+180` right).
