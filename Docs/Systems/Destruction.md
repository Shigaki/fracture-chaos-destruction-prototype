# Chaos Destruction

## What it does

Destructible props use Unreal's Chaos physics. Impact is server-authoritative and multicasted so all clients see the same fracture. Debris can deal damage and tracks hit actors to prevent double-hits.

## Key Classes

| Class | Role |
|-------|------|
| `AUNSDestructibleActor` | Base destructible — owns GeometryCollection, handles impact RPC |
| `UGeometryCollectionComponent` | Chaos fracture component |
| `FActiveDebris` | Struct tracking a debris piece + its `DamagedActors` set |

## Impact Flow

```
Something hits AUNSDestructibleActor (server)
  → Server_ReceiveImpact RPC
  → Multicast_ApplyImpulse (all clients)
  → GeometryCollectionComponent fractures
  → Debris pieces become active
  → Each piece collision → damage check (per FActiveDebris)
```

## Debris Hit Tracking

Active debris is tracked in `TArray<FActiveDebris>`. Each `FActiveDebris` has a `DamagedActors` `TSet<AActor*>` — if an actor is already in the set, the hit is ignored. This prevents a tumbling debris piece from hitting the same character 10 times.

The set is cleared when the debris comes to rest (or after a timeout).

## Collision

Debris uses the `Debris` collision channel defined in `DefaultEngine.ini`. Pawns and destructibles must respond to this channel to receive debris hits.

## Gotchas

- `ReceiveImpact` is a **Server RPC** — never apply impulse directly from a client hit event
- `Multicast_ApplyImpulse` is `Unreliable` — debris appearance is cosmetic; actual fracture state is managed server-side
- The `Debris` channel must be enabled on any actor that should take debris damage — check `DefaultEngine.ini` collision responses

## Related Systems

[[Networking]]
[[Combat]]
