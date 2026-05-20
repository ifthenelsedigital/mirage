// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "Enemy.h"
#include "Attack.generated.h"

/**
 * 
 */
UCLASS()
class MIRAGE_API UAttack : public UBTTask_BlackboardBase
{
	GENERATED_BODY()

public:
	UAttack(FObjectInitializer const& ObjectInitializer);
	EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& behaviorTreeComponent, uint8* NodeMemory);

	bool isAttackMontageFinished(AEnemy* enemy);
};
