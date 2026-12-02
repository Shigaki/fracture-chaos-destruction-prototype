#pragma once

UENUM()
enum class EUNSInteractionType : uint8
{
	None,
	Pickup,
	Drop,
	Open,
	Close,
	Toggle,
	Insert,
};
