# How To: Add a New Item

## 1. Create the Item Actor

Create a Blueprint actor that implements `UNSInteractableInterface`. This interface is what the `UNSInteractorComponent` on the player detects via `InteractTrace`.

At minimum, implement:
- `GetInteractText` — display name shown in UI
- `OnInteract` — called when the player interacts (usually triggers pickup)

## 2. Set Collision

The item must respond to the `InteractTrace` collision channel so the player's trace can find it:
- Open the item BP → Collision settings
- Set `InteractTrace` channel response to **Block**

Also set the mesh collision profile appropriately for physics (if the item is throwable, it needs a physics-enabled collision preset).

## 3. Register with Inventory

When `OnInteract` fires, call the server RPC on the player's inventory component:

```cpp
// From the item actor's OnInteract implementation (called on server via RPC):
AUNSPlayerCharacter* Player = Cast<AUNSPlayerCharacter>(Interactor);
if (IsValid(Player) && IsValid(Player->InventoryComponent))
{
    Player->InventoryComponent->Server_PickupItem(this);
}
```

`UUNSInventoryComponent` handles the rest: ownership, attachment, replication.

## 4. Set Up Throwing (if throwable)

If the item should be throwable:
- Ensure the item has a `UStaticMeshComponent` or `USkeletalMeshComponent` with **Simulate Physics** enabled (toggled off while held, on when thrown)
- The inventory component calls `Server_ThrowItem` and applies an impulse — the item just needs physics to be enabled when released

Throw strength and charge time are configured globally in `Config/DefaultGame.ini` → `UNSInventorySettings`. Per-item throw strength overrides can be added as a property on the item actor if needed.

## 5. Verify

- Place the item in `L_Sandbox`
- Walk up to it — confirm the interact prompt appears
- Interact — confirm the item attaches to the player
- Throw — confirm it launches with physics
- Check in multiplayer (2 clients) that the held state replicates correctly

## Related

[[Inventory]]
[[Networking]]
