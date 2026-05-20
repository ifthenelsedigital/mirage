// Fill out your copyright notice in the Description page of Project Settings.


#include "IsPlayerInRange.h"
#include "Kismet/GameplayStatics.h"
#include "EnemyController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "EnemyKeys.h"

UIsPlayerInRange::UIsPlayerInRange()
{
	bNotifyBecomeRelevant = true;
	NodeName = TEXT("Is Player In Range");
}

void UIsPlayerInRange::OnBecomeRelevant(UBehaviorTreeComponent& treeComponent, uint8* nodeMem)
{
	Super::OnBecomeRelevant(treeComponent, nodeMem);

	AEnemyController* enemyController = Cast<AEnemyController>(treeComponent.GetAIOwner());
	APawn* enemyPawn = enemyController->GetPawn();

	APlayerController* playerController = UGameplayStatics::GetPlayerController(this, 0);
	APawn* playerPawn = playerController->GetPawn();

	float distance = FVector::Dist(enemyPawn->GetActorLocation(), playerPawn->GetActorLocation());

	bool bInRange = distance <= 200.f; 

	enemyController->GetEnemyBlackboardComponent()->SetValueAsBool(EnemyKeys::isPlayerInRange, bInRange);
}
