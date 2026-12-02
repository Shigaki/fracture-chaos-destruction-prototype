#pragma once

#include "GameplayTagContainer.h"
#include "NativeGameplayTags.h"

namespace UNSGameplayTags
{
	// Input
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_Interact);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_LightAttack);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_UseHeldItem);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_Dash);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_Aim);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_HeavyAttack);

	// Abilities
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Interact);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_LightAttack);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_UseHeldItem);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Dash);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Aim);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ThrowHeldItem);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ChargedAttack);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_DashAttack);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_HitReact);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Heavy);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ChargedHeavyAttack);

	// States
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Invulnerable);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_HoldingItem);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Dashing);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Aiming);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Attacking);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Charging);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Dead);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Stunned);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Airborne);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_HitReact);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Staggered);

	// Status
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Burning);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Chilled);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Frozen);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Bleeding);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Poisoned);

	// Cooldowns
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Default);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Global);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Interact);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Attack_Light);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Attack_Charged);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Attack_Heavy);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Attack_HeavyCharged);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Throw);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Dash);

	// Events
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_CancelAction);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_ConfirmActionPressed);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_ConfirmActionReleased);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Ability_HitWindow_Begin);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Ability_HitWindow_End);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Attack_TriggerLight);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Attack_TriggerCharged);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Attack_TriggerHeavy);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Attack_TriggerHeavyCharged);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Attack_Escalate);

	// UI Events
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(UIEvent_ChargeStarted);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(UIEvent_ChargeReleased);

	// Enemy abilities
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Enemy_Primary);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Enemy_Secondary);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Enemy_Primary);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Enemy_Secondary);

	// Data — SetByCaller magnitudes passed on GE specs
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Damage);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_ManaCost);

	// Damage source type — set as Asset Tags on status-effect GEs in Blueprint
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_Burning);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_Bleeding);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_Poisoned);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_Chilled);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_Frozen);

	// Hit result tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Hit_Critical);

	// Impact weight — set as Asset Tags on damage GEs in Blueprint
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Impact_Light);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Impact_Heavy);

	// Hit react trigger events — sent to the target's ASC
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_HitReact_Light);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_HitReact_Heavy);

	// UI widget stack layers — see UUNSUISubsystem
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(UI_Layer_Game);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(UI_Layer_Menu);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(UI_Layer_Modal);
}
