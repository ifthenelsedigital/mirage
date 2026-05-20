// Fill out your copyright notice in the Description page of Project Settings.


#include "ChasePlayer.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Runtime/NavigationSystem/Public/NavigationSystem.h"
#include "EnemyController.h"
#include "EnemyKeys.h"
#include "Kismet/GameplayStatics.h"

UChasePlayer::UChasePlayer(FObjectInitializer const& ObjectInitializer)
{
	NodeName = TEXT("Chase Player");
}
EBTNodeResult::Type UChasePlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	// Get AI Controller
	auto const aiController = Cast<AEnemyController>(OwnerComp.GetAIOwner());

	//Get nav system
	UNavigationSystemV1* navSystem = UNavigationSystemV1::GetCurrent(GetWorld());



	if (navSystem)
	{
		//get player location
		FVector playerLocation = aiController->GetEnemyBlackboardComponent()->GetValueAsVector(EnemyKeys::targetLocation);
		aiController->MoveToLocation(playerLocation);
	}

	FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
	return EBTNodeResult::Succeeded;
}
