// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "EnemyController.generated.h"

/**
 * 
 */
UCLASS()
class MIRAGE_API AEnemyController : public AAIController
{
	GENERATED_BODY()
	
public:
	AEnemyController(FObjectInitializer const& ObjectInitializer);

	void BeginPlay() override;
	void OnPossess(APawn* InPawn) override;

	class UBlackboardComponent* GetEnemyBlackboardComponent() const;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "AI")
	class UBehaviorTree* enemyBehaviorTree;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "AI")
	class UBehaviorTreeComponent* enemyBehaviorTreeComponent;

private:
	class UBlackboardComponent* enemyBlackboardComponent;
};