# Pilot vehicle preview assets

Converted for the native Motor Rock R3D renderer from local GLB references in `References/vehicles`. Source GLBs are not copied or modified.
To match the four established previews, each source GLB is imported into Blender, decimated to 2%, and re-exported as GLB before R3D conversion. The re-exported base-color image is retained in the `.planet` manifest; UV V coordinates are flipped for the native R3D renderer.
Only pilots with matching vehicle GLB references are included.

## axel-ryder
- Asset: axel-ryder-tripo-v1.glb (axel-ryder-tripo-v1.glb)
- Author: unknown
- License: unknown
- Source: unknown
- Converted vertices: 77830; primitives: 1; embedded images: 3; animation channels: 0

## brok-thorn
- Asset: brok_thorn.glb (brok_thorn.glb)
- Author: unknown
- License: unknown
- Source: unknown
- Converted vertices: 82583; primitives: 1; embedded images: 3; animation channels: 0

## leonard-lyon
- Asset: leonard_lyon.glb (leonard_lyon.glb)
- Author: unknown
- License: unknown
- Source: unknown
- Converted vertices: 87258; primitives: 1; embedded images: 3; animation channels: 0

## neon-kira
- Asset: neon_kira.glb (neon_kira.glb)
- Author: unknown
- License: unknown
- Source: unknown
- Converted vertices: 80587; primitives: 1; embedded images: 3; animation channels: 0

## rox-z7
- Asset: `References/vehicles/rox_z7_car.glb`
- Author: Riffshot Racing project owner (Tripo-assisted model)
- Source: project reference; the owner authorized publication in this repository.
- Converted vertices: 74143; triangles: 96985; primitives: 1; embedded images: 3

## vyra-noctis
- Asset: `References/vehicles/vyra_noctis_car.glb`
- Author: Riffshot Racing project owner (Tripo-assisted model)
- Source: project reference; the owner authorized publication in this repository.
- Converted vertices: 74879; triangles: 96988; primitives: 1; embedded images: 3

## dagger-raven
- Asset: `References/vehicles/dagger_raven_car.glb`
- Author: Riffshot Racing project owner (Tripo-assisted model)
- Source: project reference; the owner authorized publication in this repository.
- Converted vertices: 79122; triangles: 95519; primitives: 1; embedded images: 3

## cyber-dragon
- Asset: `References/vehicles/cyber_dragon_car.glb`
- Author: Riffshot Racing project owner (Tripo-assisted model)
- Source: project reference; the owner authorized publication in this repository.
- Converted vertices: 75476; triangles: 96994; primitives: 1; embedded images: 3

## drax-mare
- Asset: `References/vehicles/drek_mare_car.glb` (mapped to catalog ID `drax-mare`)
- Author: Riffshot Racing project owner (Tripo-assisted model)
- Source: project reference; the owner authorized publication in this repository.
- Converted vertices: 75837; triangles: 96902; primitives: 1; embedded images: 3

## Validation

Staged textured renders were reviewed for all five converted vehicles. Blender asset QA reports 211–319 overlapping coplanar triangle pairs (1 mm detector); the established Neon preview reports 320 with the same check. None of the five has floating parts or non-manifold edges. Native-game review of these refreshed files still requires reloading the pilot-selection scene.
