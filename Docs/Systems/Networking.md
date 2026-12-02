# Networking

## What it does

Multiplayer via Steam (`OnlineSubsystemSteam` + `SteamSockets`). Standard Unreal replication with authority-only gameplay state and per-system client prediction.

## Core Rules

| Rule | Example |
|------|---------|
| Server RPCs validate predicted client actions | `Server_ExecuteDash` + `DashValidationTolerance` |
| Visual-only effects: `NetMulticast, Unreliable` | `Multicast_DashEffect` |
| All gameplay state changes: authority-only + replicated | Abilities, attributes, item holding |
| Prediction is per-system | `Predict_PickupItem` in `UUNSInventoryComponent` |

## Authority vs. Client

- **Server only**: AI logic, ability grants, attribute changes, item ownership, damage application
- **Replicated (server writes, clients read)**: attributes, `CurrentTarget`, held items
- **Multicast unreliable**: dash VFX/SFX, hit impact effects

## Dash Validation Pattern

The dash uses client-side prediction with server validation:
1. Client predicts dash locally (`Predict_Dash`)
2. Client sends `Server_ExecuteDash` RPC with predicted position
3. Server validates within `DashValidationTolerance`
4. If valid: server applies dash, triggers `Multicast_DashEffect`
5. If invalid: server corrects client position

## Collision Profile During Dash

`DashingProfile` is swapped onto the player during a dash to allow pass-through. Swapped back on dash end. Defined in `DefaultEngine.ini`.

## Collision Channels

| Channel | Purpose |
|---------|---------|
| `InteractTrace` | Interaction range queries |
| `Projectile` | Projectile collision profile |
| `Debris` | Chaos debris hits |
| `DashingProfile` | Player collision during dash (pass-through) |

## Gotchas

- Never apply damage or change state from a client — always go through a Server RPC
- `NetMulticast, Unreliable` can be dropped — never rely on it for gameplay state, only cosmetics
- GAS handles its own replication for ability activation and attribute changes — don't replicate these manually

## Related Systems

[[GAS]]
[[Inventory]]
[[Destruction]]
