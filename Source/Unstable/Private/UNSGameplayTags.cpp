#include "UNSGameplayTags.h"

namespace UNSGameplayTags
{
	// ======================
	// Input
	// ======================

	UE_DEFINE_GAMEPLAY_TAG(Input, "Input");
	UE_DEFINE_GAMEPLAY_TAG(Input_Interact, "Input.Interact");
	UE_DEFINE_GAMEPLAY_TAG(Input_LightAttack, "Input.LightAttack");
	UE_DEFINE_GAMEPLAY_TAG(Input_UseHeldItem, "Input.UseHeldItem");
	UE_DEFINE_GAMEPLAY_TAG(Input_Dash, "Input.Dash");
	UE_DEFINE_GAMEPLAY_TAG(Input_Aim, "Input.Aim");
	UE_DEFINE_GAMEPLAY_TAG(Input_HeavyAttack, "Input.HeavyAttack");

	// ======================
	// Abilities
	// ======================

	UE_DEFINE_GAMEPLAY_TAG(Ability, "Ability");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Interact, "Ability.Interact");
	UE_DEFINE_GAMEPLAY_TAG(Ability_LightAttack, "Ability.LightAttack");
	UE_DEFINE_GAMEPLAY_TAG(Ability_UseHeldItem, "Ability.UseHeldItem");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Dash, "Ability.Dash");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Aim, "Ability.Aim");
	UE_DEFINE_GAMEPLAY_TAG(Ability_ThrowHeldItem, "Ability.ThrowHeldItem");
	UE_DEFINE_GAMEPLAY_TAG(Ability_ChargedAttack, "Ability.ChargedAttack");
	UE_DEFINE_GAMEPLAY_TAG(Ability_DashAttack, "Ability.DashAttack");
	UE_DEFINE_GAMEPLAY_TAG(Ability_HitReact, "Ability.HitReact");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Heavy, "Ability.Heavy");
	UE_DEFINE_GAMEPLAY_TAG(Ability_ChargedHeavyAttack, "Ability.ChargedHeavyAttack");

	// ======================
	// States
	// ======================

	UE_DEFINE_GAMEPLAY_TAG(State, "State");
	UE_DEFINE_GAMEPLAY_TAG(State_Invulnerable, "State.Invulnerable");
	UE_DEFINE_GAMEPLAY_TAG(State_HoldingItem, "State.HoldingItem");
	UE_DEFINE_GAMEPLAY_TAG(State_Dashing, "State.Dashing");
	UE_DEFINE_GAMEPLAY_TAG(State_Aiming, "State.Aiming");
	UE_DEFINE_GAMEPLAY_TAG(State_Attacking, "State.Attacking");
	UE_DEFINE_GAMEPLAY_TAG(State_Charging, "State.Charging");
	UE_DEFINE_GAMEPLAY_TAG(State_Dead, "State.Dead");
	UE_DEFINE_GAMEPLAY_TAG(State_Stunned, "State.Stunned");
	UE_DEFINE_GAMEPLAY_TAG(State_Airborne, "State.Airborne");
	UE_DEFINE_GAMEPLAY_TAG(State_HitReact, "State.HitReact");
	UE_DEFINE_GAMEPLAY_TAG(State_Staggered, "State.Staggered");


	// ======================
	// Status Effects
	// ======================

	UE_DEFINE_GAMEPLAY_TAG(Status, "Status");
	UE_DEFINE_GAMEPLAY_TAG(Status_Burning, "Status.Burning");
	UE_DEFINE_GAMEPLAY_TAG(Status_Chilled, "Status.Chilled");
	UE_DEFINE_GAMEPLAY_TAG(Status_Frozen, "Status.Frozen");
	UE_DEFINE_GAMEPLAY_TAG(Status_Bleeding, "Status.Bleeding");
	UE_DEFINE_GAMEPLAY_TAG(Status_Poisoned, "Status.Poisoned");


	// ======================
	// Cooldowns
	// ======================

	UE_DEFINE_GAMEPLAY_TAG(Cooldown, "Cooldown");
	UE_DEFINE_GAMEPLAY_TAG(Cooldown_Default, "Cooldown.Default");
	UE_DEFINE_GAMEPLAY_TAG(Cooldown_Global, "Cooldown.Global");
	UE_DEFINE_GAMEPLAY_TAG(Cooldown_Interact, "Cooldown.Interact");
	UE_DEFINE_GAMEPLAY_TAG(Cooldown_Attack_Light, "Cooldown.Attack.Light");
	UE_DEFINE_GAMEPLAY_TAG(Cooldown_Attack_Charged, "Cooldown.Attack.Charged");
	UE_DEFINE_GAMEPLAY_TAG(Cooldown_Attack_Heavy, "Cooldown.Attack.Heavy");
	UE_DEFINE_GAMEPLAY_TAG(Cooldown_Attack_HeavyCharged, "Cooldown.Attack.HeavyCharged");
	UE_DEFINE_GAMEPLAY_TAG(Cooldown_Throw, "Cooldown.Throw");
	UE_DEFINE_GAMEPLAY_TAG(Cooldown_Dash, "Cooldown.Dash");

	// ======================
	// Events
	// ======================

	UE_DEFINE_GAMEPLAY_TAG(Event_CancelAction, "Event.CancelAction");
	UE_DEFINE_GAMEPLAY_TAG(Event_ConfirmActionPressed, "Event.ConfirmActionPressed");
	UE_DEFINE_GAMEPLAY_TAG(Event_ConfirmActionReleased, "Event.ConfirmActionReleased");
	UE_DEFINE_GAMEPLAY_TAG(Event_Ability_HitWindow_Begin, "Event.Ability.HitWindow.Begin");
	UE_DEFINE_GAMEPLAY_TAG(Event_Ability_HitWindow_End, "Event.Ability.HitWindow.End");
	UE_DEFINE_GAMEPLAY_TAG(Event_Attack_TriggerLight, "Event.Attack.TriggerLight");
	UE_DEFINE_GAMEPLAY_TAG(Event_Attack_TriggerCharged, "Event.Attack.TriggerCharged");
	UE_DEFINE_GAMEPLAY_TAG(Event_Attack_TriggerHeavy, "Event.Attack.TriggerHeavy");
	UE_DEFINE_GAMEPLAY_TAG(Event_Attack_TriggerHeavyCharged, "Event.Attack.TriggerHeavyCharged");
	UE_DEFINE_GAMEPLAY_TAG(Event_Attack_Escalate, "Event.Attack.Escalate");

	// ======================
	// UI Events
	// ======================

	UE_DEFINE_GAMEPLAY_TAG(UIEvent_ChargeStarted, "Event.UI.ChargeStarted");
	UE_DEFINE_GAMEPLAY_TAG(UIEvent_ChargeReleased, "Event.UI.ChargeReleased");

	// ======================
	// Enemy Abilities
	// ======================

	UE_DEFINE_GAMEPLAY_TAG(Ability_Enemy_Primary,    "Ability.Enemy.Primary");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Enemy_Secondary,  "Ability.Enemy.Secondary");
	UE_DEFINE_GAMEPLAY_TAG(Cooldown_Enemy_Primary,   "Cooldown.Enemy.Primary");
	UE_DEFINE_GAMEPLAY_TAG(Cooldown_Enemy_Secondary, "Cooldown.Enemy.Secondary");

	// ======================
	// Data
	// ======================

	UE_DEFINE_GAMEPLAY_TAG(Data_Damage, "Data.Damage");
	UE_DEFINE_GAMEPLAY_TAG(Data_ManaCost, "Data.ManaCost");

	// ======================
	// Damage Source Types
	// ======================

	UE_DEFINE_GAMEPLAY_TAG(Damage_Type_Burning,  "Damage.Type.Burning");
	UE_DEFINE_GAMEPLAY_TAG(Damage_Type_Bleeding, "Damage.Type.Bleeding");
	UE_DEFINE_GAMEPLAY_TAG(Damage_Type_Poisoned, "Damage.Type.Poisoned");
	UE_DEFINE_GAMEPLAY_TAG(Damage_Type_Chilled,  "Damage.Type.Chilled");
	UE_DEFINE_GAMEPLAY_TAG(Damage_Type_Frozen,   "Damage.Type.Frozen");

	// ======================
	// Hit Results
	// ======================

	UE_DEFINE_GAMEPLAY_TAG(Hit_Critical, "Hit.Critical");

	// ======================
	// Impact Weight
	// ======================

	UE_DEFINE_GAMEPLAY_TAG(Impact_Light, "Impact.Light");
	UE_DEFINE_GAMEPLAY_TAG(Impact_Heavy, "Impact.Heavy");

	// ======================
	// Hit React Events
	// ======================

	UE_DEFINE_GAMEPLAY_TAG(Event_HitReact_Light, "Event.HitReact.Light");
	UE_DEFINE_GAMEPLAY_TAG(Event_HitReact_Heavy, "Event.HitReact.Heavy");

	// ======================
	// UI widget stack layers
	// ======================

	UE_DEFINE_GAMEPLAY_TAG(UI_Layer_Game, "UI.Layer.Game");
	UE_DEFINE_GAMEPLAY_TAG(UI_Layer_Menu, "UI.Layer.Menu");
	UE_DEFINE_GAMEPLAY_TAG(UI_Layer_Modal, "UI.Layer.Modal");
}