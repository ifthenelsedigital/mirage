// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerLocator.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Runtime/NavigationSystem/Public/NavigationSystem.h"
#include "EnemyController.h"
#include "EnemyKeys.h"
#include "Kismet/GameplayStatics.h"

UPlayerLocator::UPlayerLocator(FObjectInitializer const& ObjectInitializer)
{
	NodeName = TEXT("Player Location");
}


EBTNodeResult::Type UPlayerLocator::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    // Get AI Controller
	auto const aiController = Cast<AEnemyController>(OwnerComp.GetAIOwner());

	//Get nav system
	UNavigationSystemV1* navSystem = UNavigationSystemV1::GetCurrent(GetWorld());

	//get player controller
	APlayerController* playerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	APawn* playerPawn = playerController->GetPawn();

	if (navSystem && playerPawn)
	{
		//setting target location to player location
		aiController->GetEnemyBlackboardComponent()->SetValueAsVector(EnemyKeys::targetLocation, playerPawn->GetActorLocation());
	}

	FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
    return EBTNodeResult::Succeeded;
}

