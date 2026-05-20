// Copyright Epic Games, Inc. All Rights Reserved.

#include "MirageGameMode.h"
#include "MirageHUD.h"
#include "MirageCharacter.h"
#include "UObject/ConstructorHelpers.h"

AMirageGameMode::AMirageGameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	/*static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPersonCPP/Blueprints/FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;*/

	// use our custom HUD class
	HUDClass = AMirageHUD::StaticClass();
}
