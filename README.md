# Hello Neighbor PSP - Prototype

This is a **starting skeleton only**.

It contains:
- Basic first-person movement
- Crouch (L Trigger)
- Simple pick-up / drop toggle (R Trigger)
- Minimal GU initialization
- Project structure ready for PSPSDK

## Controls
- Triangle / Cross / Square / Circle or Analog : Move
- D-Pad : Look
- L Trigger : Crouch toggle
- R Trigger : Pick up / Drop (simple flag)
- Start : Exit

## What is NOT included
- Full game levels
- Neighbor AI
- Real 3D models / collision
- Cutscenes
- Inventory system
- Sound
- Converted hands model (your FBX is in assets/hands but needs conversion)
- The animation GLB (in assets/anim, needs conversion)

## How to build
You need a working PSPSDK environment.

```bash
make
```

This will produce `EBOOT.PBP`.

## Assets
- `assets/hands/` contains the first-person hands FBX + texture you provided
- `assets/anim/` contains the GLB animation you provided

These must be converted to a format the homebrew can load (custom binary mesh, MD2-style, or raw vertex arrays). PSP cannot load FBX or GLB directly.

## Important
This is a prototype foundation, not a finished game.
A full Hello Neighbor remake on PSP is a large project that requires significant additional work.
