# Fracture: Chaos Destruction Co-op Prototype (UE5 / C++)

![Directional pillar break](Media/pillar_break.gif)

A top-down co-op melee prototype built in **Unreal Engine 5.7 and C++**. It was built to explore **networked Chaos destruction**: a pillar breaks in the direction it was hit, its debris damages whoever it lands on, enemies shatter into fractured geometry when they die, and the host and clients all see the same collapse.

> **Status: archived prototype.** I'm not developing it further. This repository has the **C++ source and config only**. `Content/` (maps, Blueprints, animations and third-party marketplace assets) is not included, so the project won't open in a playable state from this repo.

<!-- Drag unstable_showcase_720p.mp4 here in the GitHub web editor; GitHub replaces it with a video link -->

---

## Highlights

| | |
|---|---|
| **Directional destruction** | A hit applies Chaos strain at the impact point, then breaking linear and angular velocity along the hit direction (flattened to XY for top-down readability) |
| **Debris that deals damage** | Each Chaos break event spawns a lightweight, server-side debris proxy (ballistic integration plus a sphere overlap) that applies a GAS damage effect once per actor |
| **Replicated destruction** | Server-authoritative break with replicated impact state; clients rebuild the same directional impulse in `OnRep` |
| **Enemies shatter on death** | Each enemy has a geometry collection, assigned from its data asset, that is swapped in on death via a multicast and pushed along the killing blow's direction |
| **GAS melee combat** | Light/heavy combo chains, charged attack, dash and dash-attack, hit-react and stagger, mana cost and regen, hitstop |
| **Co-op sessions** | Steam OnlineSubsystem (SteamSockets) for create, find and join, a lobby, and a listen server |
| **UI architecture** | CommonUI layer stacks keyed by gameplay tags, plus MVVM view models for the HUD, lobby and session list |

---

## Destruction and networking

`AUNSDestructibleActor` (`Source/Unstable/.../ChaosDestruction/Actors`)

```
Melee sweep hits a GC chunk (HitResult.Item = chunk index)
        │
        ▼
ReceiveImpact(dir, point, force, itemIndex)        ── server only, ignored once broken
        │
        ├─ ApplyExternalStrain(itemIndex, point, radius, depth 1, factor 0.5)
        ├─ ApplyBreakingLinear/AngularVelocity     ── directional push, no Z spin
        └─ bHasBroken + impact dir/point/index     ── replicated (quantized vectors)
                │
                ▼
        OnRep_BrokenState (clients)                ── replay the same directional impulse
```

- **Bandwidth-aware GC replication.** Only the root and main-chunk levels replicate (`SetReplicationAbandonAfterLevel(1)`). Small leaf pieces simulate locally on each client from the initial break velocity, so the collapse reads the same everywhere without streaming every fragment.
- **Debris damage without physics callbacks.** On the server, `OnChaosBreakEvent` records each broken chunk's location, velocity and extents in an `FActiveDebris` proxy. Tick integrates gravity, ends the proxy when it hits the ground or its lifetime runs out, and overlap-tests pawns. A per-debris `DamagedActors` set prevents the same chunk from hitting an actor twice.
- **Tunable without recompiling.** Break strain, radius, impulse strength, debris damage effect and per-level collision profiles are all `EditAnywhere`. A console variable draws the debris proxies and impulse vectors for debugging.

---

## Combat (GAS)

- `UUNSAttackChainAbility` coordinates tap vs hold (light combo or charged attack) and is bound to input through asset tags. Dash, holding an item and hit-react block activation through tags, so the inputs can't race each other.
- `UUNSMeleeHitDetector` runs anim-notify-driven sphere sweeps within a hit window. It filters targets by facing cone and passes the GC chunk index through to destructibles.
- Gameplay effects cover default attributes, mana cost and regen, cooldowns, stagger, invulnerability during dash, and movement penalties while attacking or charging.
- `UUNSHitstopComponent` adds short per-actor `CustomTimeDilation` on impact.
- Enemy AI: a controller with move/attack logic and characters driven by data assets (`UUNSEnemyData`).

## Multiplayer and UI

- `UUNSSessionSubsystem` handles create, find, join and destroy for Steam sessions, plus the lobby and match start.
- `UUNSUISubsystem` provides CommonUI activatable-widget stacks per `UI.Layer.*` tag (Game, Menu, Modal) and captures input automatically for menu and modal layers.
- MVVM view models cover the HUD, lobby player entries and session results.

## Project layout

```
Source/Unstable/
├── Characters/          UNSCharacter → Player / Enemy
├── Controllers/         Player, Enemy AI, Menu, Lobby, CheatManager
├── Core/                GameMode, GameState, PlayerState, spawner
├── Systems/
│   ├── AbilitySystem/   ASC, AttributeSet, Abilities/, Effects/
│   ├── ChaosDestruction/
│   ├── Combat/          hit detector, hit window notify, hitstop, attack data
│   ├── Session/         Steam sessions
│   ├── InteractionSystem/, InventorySystem/, Waypoint/
└── UI/                  UISubsystem, view models, widgets
```

## Tech

Unreal Engine 5.7 · C++ · Chaos Destruction (Geometry Collections) · Gameplay Ability System · CommonUI · MVVM · StateTree · OnlineSubsystemSteam / SteamSockets

## Credits

Some animations, VFX and props in the footage are third-party assets from Fab, including the [Mage Animation Pack](https://fab.com/s/d4ce5045f7c4) by 9CG. They're licensed to me and are **not** redistributed in this repository.

---

*Leandro Shigaki · [github.com/Shigaki](https://github.com/Shigaki)*
