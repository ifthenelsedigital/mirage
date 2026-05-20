// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "IsPlayerInRange.generated.h"

/**
 * 
 */
UCLASS()
class MIRAGE_API UIsPlayerInRange : public UBTService_BlackboardBase
{
	GENERATED_BODY()
	
public:
	UIsPlayerInRange();

	void OnBecomeRelevant(UBehaviorTreeComponent& treeComponent, uint8* nodeMem);

	float Range = 100.f;
};
