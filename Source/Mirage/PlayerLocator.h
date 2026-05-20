// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "PlayerLocator.generated.h"

/**
 * 
 */
UCLASS()
class MIRAGE_API UPlayerLocator : public UBTTask_BlackboardBase
{
	GENERATED_BODY()
	
public:
	UPlayerLocator(FObjectInitializer const& ObjectInitializer);
	EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& behaviorTreeComponent, uint8* NodeMemory);
};
