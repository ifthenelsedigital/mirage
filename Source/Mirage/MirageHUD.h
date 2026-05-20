// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once 

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MirageHUD.generated.h"

UCLASS()
class AMirageHUD : public AHUD
{
	GENERATED_BODY()

public:
	AMirageHUD();

	/** Primary draw call for the HUD */
	virtual void DrawHUD() override;

	UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
	void ShowWaveText(int32 waveNumber);


private:
	/** Crosshair asset pointer */
	class UTexture2D* CrosshairTex;

};

