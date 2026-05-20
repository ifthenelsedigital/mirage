// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GameplayManager.generated.h"

/**
 * 
 */
UCLASS()
class MIRAGE_API UGameplayManager : public UGameInstance
{
	GENERATED_BODY()
	
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
	int playerScore = 0;
};
